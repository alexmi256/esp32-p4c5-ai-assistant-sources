/*
 * Isolated Dual MAX98357A Stereo Playback Test (Stage 3B — Issue #21)
 *
 * Drives the Adafruit Dual MAX98357A stereo Class-D amplifier on I2S_NUM_1 in
 * temporary I2S_ROLE_MASTER mode at 16,000 Hz / 32-bit stereo slots
 * (1.024 MHz BCLK, 64x LRCK, MCLK unused) — matching the exact bus rate
 * bench-verified on the reSpeaker Flex XVF3800 in Stage 3A (#20).
 *
 * SAFETY:
 * - Keep the reSpeaker Flex COMPLETELY UNPLUGGED from GPIO27/GPIO28/GPIO30!
 *   This firmware drives BCLK (GPIO27) and WS/LRC (GPIO28) as outputs.
 * - Stage 3B -> 3C transition: do NOT reconnect the Flex until Stage 3C
 *   flashes I2S_ROLE_SLAVE firmware onto the ESP32-P4.
 * - Default tone amplitude is capped at -18 dBFS (~12.6% full scale) so
 *   initial bench checks draw low current (~25-50 mA stereo at 9 dB gain).
 * - Does not initialize or touch NVS, preserving XiaoZhi Wi-Fi/activation data.
 */

#include <inttypes.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "driver/gpio.h"
#include "driver/i2s_std.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define TEST_I2S_PORT        I2S_NUM_1
#define TEST_I2S_BCLK_GPIO   GPIO_NUM_27 /* P4C5 J2-32 -> MAX98357 BCLK */
#define TEST_I2S_WS_GPIO     GPIO_NUM_28 /* P4C5 J2-29 -> MAX98357 LRC  */
#define TEST_I2S_DOUT_GPIO   GPIO_NUM_30 /* P4C5 J2-27 -> MAX98357 DIN  */

#define TEST_SAMPLE_RATE_HZ  16000U      /* Stage 3A (#20) verified rate */
#define TEST_LEFT_FREQ_HZ    440.0       /* A4 — distinct lower pitch    */
#define TEST_RIGHT_FREQ_HZ   660.0       /* E5 — distinct higher pitch   */

/*
 * Capped at -18 dBFS (~0.1259 full scale) for gentle desk volume and low
 * current draw (~25-50 mA stereo into 8 ohm at 9 dB gain).
 * Raise toward -6 dBFS only when MAX98357 VIN is on the dedicated 5 V / 3 A PSU.
 */
#define TONE_AMPLITUDE_DBFS  (-18.0)

#define CHUNK_FRAMES         320U        /* 20 ms per DMA write @ 16 kHz */
#define FADE_MS              15U         /* Cosine-free linear clickless ramp */
#define TONE_DURATION_MS     2000U
#define SHORT_PAUSE_MS       500U
#define CYCLE_PAUSE_MS       2000U

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static const char *TAG = "max98357_test";

static int32_t s_pcm_buf[CHUNK_FRAMES * 2]; /* Interleaved [L, R] 32-bit slots */

static esp_err_t init_i2s_master_tx(i2s_chan_handle_t *out_tx_chan)
{
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(TEST_I2S_PORT, I2S_ROLE_MASTER);
    chan_cfg.auto_clear = true; /* Output zeros on DMA underflow */

    i2s_chan_handle_t tx_chan = NULL;
    ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, &tx_chan, NULL));

    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(TEST_SAMPLE_RATE_HZ),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = TEST_I2S_BCLK_GPIO,
            .ws = TEST_I2S_WS_GPIO,
            .dout = TEST_I2S_DOUT_GPIO,
            .din = I2S_GPIO_UNUSED,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };

    ESP_ERROR_CHECK(i2s_channel_init_std_mode(tx_chan, &std_cfg));
    ESP_ERROR_CHECK(i2s_channel_enable(tx_chan));

    *out_tx_chan = tx_chan;
    return ESP_OK;
}

static void stream_silence_ms(i2s_chan_handle_t tx_chan, uint32_t duration_ms)
{
    const uint32_t total_frames = (TEST_SAMPLE_RATE_HZ * duration_ms) / 1000U;
    memset(s_pcm_buf, 0, sizeof(s_pcm_buf));

    uint32_t remaining = total_frames;
    while (remaining > 0U) {
        uint32_t n = (remaining > CHUNK_FRAMES) ? CHUNK_FRAMES : remaining;
        size_t bytes_written = 0;
        ESP_ERROR_CHECK(i2s_channel_write(tx_chan, s_pcm_buf, n * 2U * sizeof(int32_t),
                                          &bytes_written, portMAX_DELAY));
        remaining -= n;
    }
}

static void stream_tone_ms(i2s_chan_handle_t tx_chan,
                           bool enable_left,
                           double left_freq_hz,
                           bool enable_right,
                           double right_freq_hz,
                           double dbfs,
                           uint32_t duration_ms)
{
    const uint32_t total_frames = (TEST_SAMPLE_RATE_HZ * duration_ms) / 1000U;
    const uint32_t fade_frames = (TEST_SAMPLE_RATE_HZ * FADE_MS) / 1000U;
    const double peak = pow(10.0, dbfs / 20.0) * (double)INT32_MAX;
    const double left_step = 2.0 * M_PI * left_freq_hz / (double)TEST_SAMPLE_RATE_HZ;
    const double right_step = 2.0 * M_PI * right_freq_hz / (double)TEST_SAMPLE_RATE_HZ;

    double left_phase = 0.0;
    double right_phase = 0.0;
    uint32_t frame_idx = 0U;

    while (frame_idx < total_frames) {
        uint32_t remaining = total_frames - frame_idx;
        uint32_t n = (remaining > CHUNK_FRAMES) ? CHUNK_FRAMES : remaining;

        for (uint32_t i = 0U; i < n; i++) {
            uint32_t global_i = frame_idx + i;
            double env = 1.0;
            if (fade_frames > 0U) {
                if (global_i < fade_frames) {
                    env = (double)global_i / (double)fade_frames;
                } else if (global_i >= total_frames - fade_frames) {
                    env = (double)(total_frames - 1U - global_i) / (double)fade_frames;
                }
            }

            int32_t left_sample = 0;
            int32_t right_sample = 0;

            if (enable_left) {
                left_sample = (int32_t)(sin(left_phase) * peak * env);
                left_phase += left_step;
                if (left_phase >= 2.0 * M_PI) {
                    left_phase -= 2.0 * M_PI;
                }
            }
            if (enable_right) {
                right_sample = (int32_t)(sin(right_phase) * peak * env);
                right_phase += right_step;
                if (right_phase >= 2.0 * M_PI) {
                    right_phase -= 2.0 * M_PI;
                }
            }

            s_pcm_buf[2U * i] = left_sample;
            s_pcm_buf[2U * i + 1U] = right_sample;
        }

        size_t bytes_written = 0;
        ESP_ERROR_CHECK(i2s_channel_write(tx_chan, s_pcm_buf, n * 2U * sizeof(int32_t),
                                          &bytes_written, portMAX_DELAY));
        frame_idx += n;
    }
}

void app_main(void)
{
    i2s_chan_handle_t tx_chan = NULL;
    ESP_ERROR_CHECK(init_i2s_master_tx(&tx_chan));

    const uint32_t bclk_hz = TEST_SAMPLE_RATE_HZ * 64U;

    ESP_LOGI(TAG, "================================================================");
    ESP_LOGI(TAG, "Stage 3B Dual MAX98357A Stereo I2S Test READY (Issue #21)");
    ESP_LOGI(TAG, "  I2S port   : I2S_NUM_1 (TEMPORARY I2S_ROLE_MASTER)");
    ESP_LOGI(TAG, "  Format     : %" PRIu32 " Hz, 32-bit stereo Philips (BCLK = %" PRIu32 " Hz, 64x)",
             (uint32_t)TEST_SAMPLE_RATE_HZ, bclk_hz);
    ESP_LOGI(TAG, "  Pins       : BCLK=GPIO%d (J2-32), WS/LRC=GPIO%d (J2-29), DOUT=GPIO%d (J2-27), MCLK=UNUSED",
             TEST_I2S_BCLK_GPIO, TEST_I2S_WS_GPIO, TEST_I2S_DOUT_GPIO);
    ESP_LOGI(TAG, "  Tone level : %.1f dBFS (capped low for safe bench check; 9 dB amp default)",
             TONE_AMPLITUDE_DBFS);
    ESP_LOGW(TAG, "  SAFETY     : Keep reSpeaker Flex DISCONNECTED until Stage 3C flashes I2S_ROLE_SLAVE!");
    ESP_LOGI(TAG, "================================================================");

    /* Stream brief initial silence so the amp locks cleanly to BCLK/LRC before first tone. */
    stream_silence_ms(tx_chan, 500U);

    uint32_t cycle = 0U;
    while (true) {
        cycle++;

        ESP_LOGI(TAG, "[cycle %" PRIu32 "] LEFT  ONLY : %.0f Hz (%.1f dBFS, %u ms)",
                 cycle, TEST_LEFT_FREQ_HZ, TONE_AMPLITUDE_DBFS, TONE_DURATION_MS);
        stream_tone_ms(tx_chan, true, TEST_LEFT_FREQ_HZ, false, 0.0,
                       TONE_AMPLITUDE_DBFS, TONE_DURATION_MS);
        stream_silence_ms(tx_chan, SHORT_PAUSE_MS);

        ESP_LOGI(TAG, "[cycle %" PRIu32 "] RIGHT ONLY : %.0f Hz (%.1f dBFS, %u ms)",
                 cycle, TEST_RIGHT_FREQ_HZ, TONE_AMPLITUDE_DBFS, TONE_DURATION_MS);
        stream_tone_ms(tx_chan, false, 0.0, true, TEST_RIGHT_FREQ_HZ,
                       TONE_AMPLITUDE_DBFS, TONE_DURATION_MS);
        stream_silence_ms(tx_chan, SHORT_PAUSE_MS);

        ESP_LOGI(TAG, "[cycle %" PRIu32 "] BOTH STEREO: L=%.0f Hz + R=%.0f Hz (%.1f dBFS, %u ms)",
                 cycle, TEST_LEFT_FREQ_HZ, TEST_RIGHT_FREQ_HZ,
                 TONE_AMPLITUDE_DBFS, TONE_DURATION_MS);
        stream_tone_ms(tx_chan, true, TEST_LEFT_FREQ_HZ, true, TEST_RIGHT_FREQ_HZ,
                       TONE_AMPLITUDE_DBFS, TONE_DURATION_MS);

        ESP_LOGI(TAG, "[cycle %" PRIu32 "] pause (%u ms silence)...", cycle, CYCLE_PAUSE_MS);
        stream_silence_ms(tx_chan, CYCLE_PAUSE_MS);
    }
}
