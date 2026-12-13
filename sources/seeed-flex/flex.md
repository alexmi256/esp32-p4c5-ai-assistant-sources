# reSpeaker Flex XVF3800 — sourced summary

Source note written 2026-12-06 from the pages linked below. This file is a
summary, not a full page extraction: the Flex wiki's pinout tables are
images, not text, so the pin tables here are transcribed from the
MakerGuides Flex tutorial (secondary source, bench-tested) and checked
against the Seeed wiki's images and text.

## What it is

The board actually used in this build.

- Product: [reSpeaker Flex XVF3800 Linear-4](https://www.seeedstudio.com/reSpeaker-Flex-XVF3800-Linear-4-p-6738.html) (no-XIAO SKU 100099135; with XIAO ESP32S3: 100026178; circular variants: 100005504 / 100070894). Price $54.90 at fetch.
- Split system: a **core board** (XMOS XVF3800, TLV320AIC3104 codec, TPA3139D2 Class-D amp, all connectors) plus a **separate mic array board** joined by a 24-pin FPC cable (0.5 mm pitch, locking latch, 20 cm cable included).
- Linear array: 4× PDM MEMS microphones, 33 mm spacing, ~180° front pickup with rear suppression. Circular array: 44 mm spacing, 360° omnidirectional. Both use the same core board; the firmware file differs (`l` vs `c`).
- Wiki: [Getting Started with reSpeaker Flex](https://wiki.seeedstudio.com/respeaker_flex_introduction/) and [Getting Started with reSpeaker Flex with XIAO ESP32S3](https://wiki.seeedstudio.com/respeaker_flex_xiao_introduction/).

## 20-pin host header

2×10, 2.54 mm. XMOS signals on every pin (MCLK X1D11, LRCK X1D01,
DATA0 X1D00, SDA X0D38, SCL X0D37, SPI
X0D39/X0D11/X0D10/X0D00, DATA1 X1D22, BCLK X1D10, 5 V, VDDIO, GNDs).
Two things to know before wiring:

- **Clock direction:** pins 1 (`MCLK`, measured **24.576 MHz** output in `reSpeaker_Flex` Issue #2), 2 (`I2S_LRCK`) and 20 (`I2S_BCLK`) are outputs from the XVF3800 across all Flex I2S firmwares — the **XVF3800 is the I2S master** and the host is the slave (see PINOUTS.md §4.5).
- **Pin 7 (`X1D13`):** confirmed `Floating / GPI1` in `respeaker_flex_xiao_gpio_control` and labelled `X1D13` in `pinheader_1.png` (Seeed's `header_pinout.jpg` and `pinheader_2.jpg` misprint `X0D13`).
- **Pin 18 (`X1D34`):** Seeed's `respeaker_flex_xiao_gpio_control` wiki calls it `Input (RO) | Floating / GPI2`, while the schematic snippet (`pinheader_1.png`) labels the net `I2S_DATA2` (with no Flex evidence it feeds the internal DAC; no full Flex schematic is published). Leave it unconnected either way.
- **Pin 19 (`I2S_DATA1`):** stereo processed output (`ch0` / left = comms AEC, `ch1` / right = ASR).

## XIAO footprint — D2 IS reset on the Flex

- D0 = XIAO GPIO1 (spare), D1 = GPIO2 (labelled `XIAO_D1` in `header_pinout.jpg`, omitted from the 4-pin header, no documented on-board connection), **D2 = GPIO3 = XVF3800 hardware reset, active low**,
  D3 = GPIO4 (spare), D4/D5 = I2C SDA/SCL (GPIO5/6), D6 = DATA1
  (GPIO43), D7 = DATA0 (GPIO44), D8 = LRCK (GPIO7), D9 = BCLK (GPIO8),
  D10 = MCLK (GPIO9). A 4-pin header next to the footprint breaks out
  GND, D3, D2, D0.
- Never hold D2 low at boot: GPIO3 is an ESP32-S3 strapping pin (JTAG
  source select).

## Firmware

- Repo: [respeaker/reSpeaker_Flex](https://github.com/respeaker/reSpeaker_Flex) — `xmos_firmwares/` (USB and I2S), `python_control/`.
- Use: `xmos_firmwares/i2s/v1.0.4/respeaker_flex_i2s_l16k2ch_v1.0.4.bin`
  (`l` = linear, `16k` = pipeline rate, `2ch` = channels). Circular
  equivalent: `respeaker_flex_i2s_c16k2ch_v1.0.4.bin`. Older flat files
  (v1.0.0 / v1.0.3, 16k and 48k, `c` and `l`) are in `xmos_firmwares/i2s/`.
- **Do not flash any USB firmware for I2S use** (it disables the I2S path).
- Flash: `dfu-util -R -e -a 1 -D <file>` on the XMOS USB-C port (near the
  RST button). I2S firmware supports I2C DFU only; USB firmware USB DFU
  only; Safe Mode firmware (factory partition) supports both.
- Safe Mode: hold the **Boot** button while powering on. No-XIAO SKUs
  ship USB firmware; XIAO SKUs ship I2S firmware — the base Linear-4
  almost certainly needs flashing to the I2S file above (confirm by USB
  enumeration on the bench).
- **Bus rate & clock direction (`reSpeaker_Flex` Issues #1 and #2):**
  - **XVF3800 is I2S master across all Flex I2S firmwares** (`respeaker/reSpeaker_Flex` Issue #1 & #2; `@Wkstr` and `@linkedupbits`), even though the repo folder/README labels them "I2S slave images" and Seeed's official `respeaker_flex_xiao_i2s` test sketch sets `cfg.is_master = true`.
  - **MCLK (`X1D11`, pin 1):** active **24.576 MHz output** (`24,576,020 Hz` measured in Issue #2). Leave unconnected on the host.
  - **Sample rate / BCLK (32-bit stereo slots — bench-verified 2026-12-13, Stage 3A `#20`):** Passive ESP32-P4 `PCNT` probing (`bench/i2s_clock_probe`, `GPIO27`/`GPIO28` strictly `GPIO_MODE_INPUT`, `U1-1 MCLK` unconnected) on `respeaker_flex_i2s_l16k2ch_v1.0.4.bin` measured **`16.000 kHz` LRCK** (`1600` edges / `100.0 ms`) and **`1.0240 MHz` BCLK** (`102394` edges / `100.0 ms`, `BCLK/LRCK = 64.00`, 32-bit stereo slots, XVF3800 = I2S master) — matching Issue #2 (`l48k2ch_v1.0.4`), `Wkstr/Respeaker-Flex-ESPHome-integration`, and Seeed's `respeaker_flex_xiao_udp_streaming`/`record_playback` sketches (`16000 Hz, 2 ch, 32-bit, is_master = false`). Conversely, the MakerGuides tutorial and `xiaozhi-esp32` observed **48 kHz** (`3.072 MHz` BCLK) on preinstalled Circular units.
  - **Resampling note:** Because `l16k2ch_v1.0.4` clocks natively at **16 kHz**, XiaoZhi needs **no resampling** on this unit. (If a different 48 kHz image were ever used, converting 16 kHz Xiaozhi audio would require **3:1 / 1:3** resampling; MakerGuides' `1:2` interpolation in `audio.cpp` / `config.h` was for **24 kHz** OpenAI audio → 48 kHz, not 16 kHz.)
  - **Bench status:** `BCLK` (`1.0240 MHz`), `LRCK` (`16.000 kHz`), master direction, and `U1` DIP pin orientation are verified (`PINOUTS.md` §4.5, Appendix `#1` & `#2`); direct oscilloscope probing of `U1-1` (`MCLK`) was skipped (no scope on hand; kept physically unconnected).

## Amp, power, buttons, LEDs

- Amp: TI TPA3139D2 stereo Class-D (datasheet: [SLOS810A](https://www.ti.com/lit/ds/symlink/tpa3139d2.pdf), 10-W stereo, 3.5–14.4 V). **Only one speaker is brought out** (single 2-pin JST, rated 10 W at 4 Ω; solder pad for a hard-wired speaker), so it drives one speaker in practice. Whether it is wired PBTL or single-channel BTL is UNVERIFIED (no Flex schematic). The dual MAX98357 is still needed for two-speaker stereo.
- Power: 5 V via USB-C, PH2.0 locking host port, or header pins 9/10 (one 5 V input at a time); **12 V via the 2-pin external power terminal (P1 priority)** for full 10 W output. 12 V + USB-C simultaneously is supported and tested. At 5 V the TPA3139D2 delivers far less than 10 W — whether 5 V suffices for 3 W / 8 Ω speakers through the Flex amp is UNVERIFIED.
- 3.5 mm jack: headphone output from the AIC3104. **Verified for the Flex: with both the jack and the JST speaker connected, audio plays only through the 3.5 mm jack.**
- Buttons: **RST** (hardware reset) + **SafeMode/Boot** (hold at power-on for Safe Mode). **No Mute button, no hardware mic-mute button.**
- LEDs: **no WS2812 ring** on the core board. Only a green PWR LED (plus the XIAO's user LED on GPIO21).
- I2C addresses: XVF3800 at **0x2C**, TLV320AIC3104 at **0x18** (the dormant 0x18 collision with the P4C5's ES8311 — both chips answer at 0x18 on the shared bus).

## 24-pin FPC mic interface

Pins 1–2 MIC_VDD (3.3 V), 3 GND, 4 MIC_CLK out (2–4 MHz), 5 GND,
6/8/10/12 MIC_D1–D4 in (only D1–D4 used by the 4-mic arrays; D5–D8
spare), odd pins GND isolation, 22–23 GPIO_1/2 expansion, 24 GND.
Full table in PINOUTS.md §4.4.
