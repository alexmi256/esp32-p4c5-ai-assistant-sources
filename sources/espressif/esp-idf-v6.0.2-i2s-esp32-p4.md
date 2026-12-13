# ESP-IDF v6.0.2 — I2S, ESP32-P4 (pointer, not a download)

Source: https://docs.espressif.com/projects/esp-idf/en/v6.0.2/esp32p4/api-reference/peripherals/i2s.html
Checked: 2026-12-06 (HTTP 200)

This is a pointer file. The ESP-IDF documentation is large, versioned, and
best read live; it is not bulk-copied into this repo. Open the URL above for
the authoritative I2S peripheral API reference for the ESP32-P4.

## Why this page matters for this project

- The ESP32-P4 has **three I2S peripherals** (I2S0, I2S1, I2S2). The wiring
  guide uses **I2S1** for the shared audio bus: GPIO27 BCLK, GPIO28 WS/LRCK,
  GPIO29 DIN (mic in from XVF3800 DATA1), GPIO30 DOUT (fan-out to XVF3800
  DATA0 as the AEC far-end reference and to both MAX98357 DIN pins).
- I2S0 (GPIO9–13) is taken by the on-board ES8311 codec on the P4C5 board
  and is not available for this bus.
- The MAX98357 needs **no MCLK** (see `sources/adafruit-max98357/`).
  On the reSpeaker Flex, `respeaker/reSpeaker_Flex` Issues #1 and #2 establish
  that all Flex I2S firmware images run with the **XVF3800 as I2S master**
  (host ESP32-P4 as I2S **slave**) and output an active **24.576 MHz MCLK** on
  the Flex 20-pin header (`U1`) pin 1 (`X1D11`) — leave pin 1 unconnected on
  the P4 to avoid output-vs-output contention. (Note: `xvf3800-datasheet-v3.2.1.md`
  §5.1.1 documents the XVF3800's chip-level MCLK/BCLK options in slave mode,
  whereas Flex firmware configures `X1D11` as a 24.576 MHz MCLK output.)
- Relevant ESP-IDF concepts on that page: I2S standard mode, **32-bit stereo
  slots** (**bench-verified 2026-12-13** via `bench/i2s_clock_probe` on
  `respeaker_flex_i2s_l16k2ch_v1.0.4.bin`: **`16.000 kHz` LRCK /
  `1.0240 MHz` BCLK**, `64×`, **XVF3800 = I2S master** — no resampling
  needed for XiaoZhi; `48 kHz` / `3.072 MHz` BCLK was only observed on
  factory-flashed Circular units), master/slave roles (P4 is **I2S slave**
  here), and the `i2s_channel` driver API.
- Xiaozhi firmware (see the `xiaozhi-esp32` submodule) uses ESP-IDF's I2S
  driver through its audio-codec layer; the draft board port in the research
  repo copies the P4 board definitions there.
