/*
 * Passive ESP32-P4 PCNT I2S Clock Probe (Stage 3A — Issue #20)
 *
 * Measures external I2S BCLK (GPIO27 / P4C5 J2-32) and LRCK (GPIO28 / P4C5 J2-29)
 * frequencies using hardware PCNT units over 100 ms sampling windows.
 *
 * SAFETY:
 * - GPIO27 and GPIO28 are configured strictly as GPIO_MODE_INPUT with weak
 *   internal pull-downs so unconnected pins read 0 Hz without ever driving
 *   the external reSpeaker Flex XVF3800 clock outputs.
 * - Never wire Flex U1-1 (MCLK, 24.576 MHz output) to the ESP32-P4.
 * - Does not initialize or touch NVS, preserving XiaoZhi Wi-Fi/activation data.
 */

#include <inttypes.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

#include "driver/gpio.h"
#include "driver/pulse_cnt.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define PROBE_BCLK_GPIO GPIO_NUM_27 /* P4C5 J2-32 <- Flex U1-20 (I2S_BCLK) */
#define PROBE_LRCK_GPIO GPIO_NUM_28 /* P4C5 J2-29 <- Flex U1-2  (I2S_LRCK) */

#define PCNT_HIGH_LIMIT 30000
#define PCNT_LOW_LIMIT  (-100)
#define SAMPLE_WINDOW_MS 100
#define REPORT_PAUSE_MS  900

static const char *TAG = "i2s_clock_probe";

static esp_err_t init_passive_input_gpio(gpio_num_t gpio)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = 1ULL << gpio,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    return gpio_config(&io_conf);
}

static esp_err_t init_pcnt_counter(gpio_num_t gpio, pcnt_unit_handle_t *out_unit)
{
    pcnt_unit_config_t unit_cfg = {
        .group_id = 0,
        .low_limit = PCNT_LOW_LIMIT,
        .high_limit = PCNT_HIGH_LIMIT,
        .flags = {
            .accum_count = 1,
        },
    };
    pcnt_unit_handle_t unit = NULL;
    ESP_ERROR_CHECK(pcnt_new_unit(&unit_cfg, &unit));

    /* Enable high-limit event so accum_count accumulates overflows past 30,000
     * (at 3.072 MHz over 100 ms, expect ~307,200 rising edges). */
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(unit, PCNT_HIGH_LIMIT));

    pcnt_chan_config_t chan_cfg = {
        .edge_gpio_num = gpio,
        .level_gpio_num = -1,
    };
    pcnt_channel_handle_t chan = NULL;
    ESP_ERROR_CHECK(pcnt_new_channel(unit, &chan_cfg, &chan));

    /* Count rising edges only; ignore falling edges. */
    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(
        chan, PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_HOLD));

    ESP_ERROR_CHECK(pcnt_unit_enable(unit));
    ESP_ERROR_CHECK(pcnt_unit_clear_count(unit));

    *out_unit = unit;
    return ESP_OK;
}

static const char *classify_clocks(double bclk_hz, double lrck_hz)
{
    if (bclk_hz < 100.0 && lrck_hz < 100.0) {
        return "NO CLOCK (unconnected or Flex unpowered)";
    }
    if (fabs(lrck_hz - 16000.0) < 500.0 && fabs(bclk_hz - 1024000.0) < 25000.0) {
        return "MATCH: 16 kHz / 1.024 MHz (32-bit stereo, 64x — NO resampling needed)";
    }
    if (fabs(lrck_hz - 48000.0) < 1500.0 && fabs(bclk_hz - 3072000.0) < 75000.0) {
        return "MATCH: 48 kHz / 3.072 MHz (32-bit stereo, 64x — 3:1/1:3 resampling needed)";
    }
    if (fabs(lrck_hz - 16000.0) < 500.0 && fabs(bclk_hz - 512000.0) < 15000.0) {
        return "MATCH: 16 kHz / 512 kHz (16-bit stereo, 32x)";
    }
    if (fabs(lrck_hz - 48000.0) < 1500.0 && fabs(bclk_hz - 1536000.0) < 40000.0) {
        return "MATCH: 48 kHz / 1.536 MHz (16-bit stereo, 32x)";
    }
    return "UNEXPECTED RATE (check wiring / common GND / Flex firmware)";
}

void app_main(void)
{
    /* Configure both probe pins strictly as inputs with weak pull-down BEFORE
     * attaching PCNT channels. */
    ESP_ERROR_CHECK(init_passive_input_gpio(PROBE_BCLK_GPIO));
    ESP_ERROR_CHECK(init_passive_input_gpio(PROBE_LRCK_GPIO));

    pcnt_unit_handle_t bclk_unit = NULL;
    pcnt_unit_handle_t lrck_unit = NULL;
    ESP_ERROR_CHECK(init_pcnt_counter(PROBE_BCLK_GPIO, &bclk_unit));
    ESP_ERROR_CHECK(init_pcnt_counter(PROBE_LRCK_GPIO, &lrck_unit));

    ESP_LOGI(TAG, "============================================================");
    ESP_LOGI(TAG, "Passive ESP32-P4 PCNT I2S Clock Probe READY");
    ESP_LOGI(TAG, "  GPIO%d (J2-32) = BCLK input (pull-down, strictly INPUT)", PROBE_BCLK_GPIO);
    ESP_LOGI(TAG, "  GPIO%d (J2-29) = LRCK input (pull-down, strictly INPUT)", PROBE_LRCK_GPIO);
    ESP_LOGI(TAG, "  Safe to wire Flex U1-20 -> J2-32, U1-2 -> J2-29, GND -> J2-3/4");
    ESP_LOGI(TAG, "  Keep Flex U1-1 (MCLK) UNCONNECTED!");
    ESP_LOGI(TAG, "============================================================");

    uint32_t sample_idx = 0;
    while (true) {
        ESP_ERROR_CHECK(pcnt_unit_clear_count(bclk_unit));
        ESP_ERROR_CHECK(pcnt_unit_clear_count(lrck_unit));

        int64_t t_start_us = esp_timer_get_time();
        ESP_ERROR_CHECK(pcnt_unit_start(bclk_unit));
        ESP_ERROR_CHECK(pcnt_unit_start(lrck_unit));

        vTaskDelay(pdMS_TO_TICKS(SAMPLE_WINDOW_MS));

        ESP_ERROR_CHECK(pcnt_unit_stop(bclk_unit));
        ESP_ERROR_CHECK(pcnt_unit_stop(lrck_unit));
        int64_t t_end_us = esp_timer_get_time();

        int bclk_edges = 0;
        int lrck_edges = 0;
        ESP_ERROR_CHECK(pcnt_unit_get_count(bclk_unit, &bclk_edges));
        ESP_ERROR_CHECK(pcnt_unit_get_count(lrck_unit, &lrck_edges));

        double elapsed_us = (double)(t_end_us - t_start_us);
        double bclk_hz = (elapsed_us > 0.0) ? ((double)bclk_edges * 1e6 / elapsed_us) : 0.0;
        double lrck_hz = (elapsed_us > 0.0) ? ((double)lrck_edges * 1e6 / elapsed_us) : 0.0;
        double ratio = (lrck_edges > 0) ? ((double)bclk_edges / (double)lrck_edges) : 0.0;

        int bclk_lvl = gpio_get_level(PROBE_BCLK_GPIO);
        int lrck_lvl = gpio_get_level(PROBE_LRCK_GPIO);

        sample_idx++;
        ESP_LOGI(TAG,
                 "[#%" PRIu32 "] win=%.1f ms | BCLK(IO27): %d edges = %.1f Hz (%.4f MHz, lvl=%d) | "
                 "LRCK(IO28): %d edges = %.1f Hz (%.3f kHz, lvl=%d) | BCLK/LRCK=%.2f | %s",
                 sample_idx,
                 elapsed_us / 1000.0,
                 bclk_edges,
                 bclk_hz,
                 bclk_hz / 1e6,
                 bclk_lvl,
                 lrck_edges,
                 lrck_hz,
                 lrck_hz / 1e3,
                 lrck_lvl,
                 ratio,
                 classify_clocks(bclk_hz, lrck_hz));

        vTaskDelay(pdMS_TO_TICKS(REPORT_PAUSE_MS));
    }
}
