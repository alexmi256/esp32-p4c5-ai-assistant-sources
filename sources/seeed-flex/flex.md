# reSpeaker Flex XVF3800 — sourced summary

Source note written 2026-12-06 from the pages linked below. This file is a
summary, not a full page extraction: the Flex wiki's pinout tables are
images, not text, so the pin tables here are transcribed from the
MakerGuides Flex tutorial (secondary source, bench-tested) and checked
against the Seeed wiki's images and text.

## What it is

The board actually used in this build — **not** the reSpeaker XVF3800 USB
4-mic array (Seeed p-6488) that an earlier version of this repo described.

- Product: [reSpeaker Flex XVF3800 Linear-4](https://www.seeedstudio.com/reSpeaker-Flex-XVF3800-Linear-4-p-6738.html) (no-XIAO SKU 100099135; with XIAO ESP32S3: 100026178; circular variants: 100005504 / 100070894). Price $54.90 at fetch.
- Split system: a **core board** (XMOS XVF3800, TLV320AIC3104 codec, TPA3139D2 Class-D amp, all connectors) plus a **separate mic array board** joined by a 24-pin FPC cable (0.5 mm pitch, locking latch, 20 cm cable included).
- Linear array: 4× PDM MEMS microphones, 33 mm spacing, ~180° front pickup with rear suppression. Circular array: 44 mm spacing, 360° omnidirectional. Both use the same core board; the firmware file differs (`l` vs `c`).
- Wiki: [Getting Started with reSpeaker Flex](https://wiki.seeedstudio.com/respeaker_flex_introduction/) and [Getting Started with reSpeaker Flex with XIAO ESP32S3](https://wiki.seeedstudio.com/respeaker_flex_xiao_introduction/).

## 20-pin host header — same signals as the USB array's J3

2×10, 2.54 mm. Same XMOS signal on every pin as the USB array's J3
(MCLK X1D11, LRCK X1D01, DATA0 X1D00, SDA X0D38, SCL X0D37, SPI
X0D39/X0D11/X0D10/X0D00, DATA1 X1D22, BCLK X1D10, 5 V, VDDIO, GNDs) —
which is why the two boards look interchangeable. Two differences:

- **Clock direction is inverted relative to the USB-array document.**
  Pins 1 (MCLK), 2 (LRCK) and 20 (BCLK) are outputs from the XVF3800
  on the Flex. See the clock-direction note in PINOUTS.md §4.5.
- **Pin 18 (X1D34) is disputed:** the USB-array docs call it DATA2
  (output to the internal DAC); the Flex header table calls it GPI2
  (input). No Flex schematic is published. Leave it unconnected either
  way.

## XIAO footprint — D2 IS reset on the Flex

- D0 = XIAO GPIO1 (spare), D1 = GPIO2 (spare, no source mentions it —
  UNVERIFIED), **D2 = GPIO3 = XVF3800 hardware reset, active low**,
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
- **Do not flash USB-array firmware onto the Flex**, and do not flash
  any USB firmware for I2S use (it disables the I2S path).
- Flash: `dfu-util -R -e -a 1 -D <file>` on the XMOS USB-C port (near the
  RST button). I2S firmware supports I2C DFU only; USB firmware USB DFU
  only; Safe Mode firmware (factory partition) supports both.
- Safe Mode: hold the **Boot** button while powering on. No-XIAO SKUs
  ship USB firmware; XIAO SKUs ship I2S firmware — the base Linear-4
  almost certainly needs flashing to the I2S file above (confirm by USB
  enumeration on the bench).
- Bus rate: **48 kHz, 2 channels, 32-bit, regardless of firmware**
  (the "16k" in the filename is the pipeline rate, not the bus rate).
  The host must resample 48 kHz ↔ 16 kHz for a 16 kHz pipeline
  (MakerGuides: 3:1 averaging on record, 1:2 interpolation on playback).

## Clock-direction conflict — the one thing not settled by the sources

- The Flex firmware repo labels `xmos_firmwares/i2s/` "I2S slave
  images", and Seeed's official Flex I2S test sketch
  ([respeaker_flex_xiao_i2s](https://wiki.seeedstudio.com/respeaker_flex_xiao_i2s/))
  sets `cfg.is_master = true` on the host. Both imply host-master.
- The MakerGuides tutorial
  ([AI Voice Assistant with reSpeaker Flex XVF3800 and XIAO ESP32S3](https://www.makerguides.com/voice-assistant-respeaker-flex-xvf3800-and-xiao-esp32s3/))
  reports the opposite from bench testing: the XVF3800 drives the bus
  at 48 kHz, the official sketch's master setting "is wrong for real
  audio" (a 16 kHz stream plays three times too fast), and its working
  sketches use `is_master = false` with the driver reporting 48 kHz,
  2 ch, 32 bit, host as slave.
- This repo follows the bench evidence (XVF3800 master, P4 slave) but
  treats it as **to be confirmed on the bench**: configure the P4 as
  slave first and look for BCLK/LRCK on the bus (see PINOUTS.md §4.5
  and the appendix). A scope check with the host in slave mode settles
  it definitively.

## Amp, power, buttons, LEDs

- Amp: TI TPA3139D2 stereo Class-D (datasheet: [SLOS810A](https://www.ti.com/lit/ds/symlink/tpa3139d2.pdf), 10-W stereo, 3.5–14.4 V). **Only one speaker is brought out** (single 2-pin JST, rated 10 W at 4 Ω; solder pad for a hard-wired speaker), so it drives one speaker in practice. Whether it is wired PBTL or single-channel BTL is UNVERIFIED (no Flex schematic). The dual MAX98357 is still needed for two-speaker stereo.
- Power: 5 V via USB-C, PH2.0 locking host port, or header pins 9/10 (one 5 V input at a time); **12 V via the 2-pin external power terminal (P1 priority)** for full 10 W output. 12 V + USB-C simultaneously is supported and tested. At 5 V the TPA3139D2 delivers far less than 10 W — whether 5 V suffices for 3 W / 8 Ω speakers through the Flex amp is UNVERIFIED.
- 3.5 mm jack: headphone output from the AIC3104. **Verified for the Flex: with both the jack and the JST speaker connected, audio plays only through the 3.5 mm jack.**
- Buttons: **RST** (hardware reset) + **SafeMode/Boot** (hold at power-on for Safe Mode). **No Mute button, no hardware mic-mute button.**
- LEDs: **no WS2812 ring** on the core board (the USB array's 12-LED DoA ring does not exist here). Only a green PWR LED (plus the XIAO's user LED on GPIO21).
- I2C addresses are the same as the USB array: XVF3800 at **0x2C**, TLV320AIC3104 at **0x18** (the dormant 0x18 collision with the P4C5's ES8311 is unchanged).

## 24-pin FPC mic interface

Pins 1–2 MIC_VDD (3.3 V), 3 GND, 4 MIC_CLK out (2–4 MHz), 5 GND,
6/8/10/12 MIC_D1–D4 in (only D1–D4 used by the 4-mic arrays; D5–D8
spare), odd pins GND isolation, 22–23 GPIO_1/2 expansion, 24 GND.
Full table in PINOUTS.md §4.4.
