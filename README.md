# ESP32-P4C5 AI Assistant — Vendor Sources

## The problem

An AI voice assistant on an OSPTEK ESP32-P4C5 board, first running [xiaozhi-esp32](https://github.com/78/xiaozhi-esp32), with a bundled SC2336 camera and a 10.1-inch MIPI-DSI touch LCD, a reSpeaker Flex XVF3800 Linear-4 mic array, a dual Adafruit MAX98357A stereo I2S amplifier, and two 3 W / 8 Ω speakers.

This repo exists to bundle all the vendor sources — schematics, datasheets, firmware, and guides — instead of guessing. The gathered sources are the basis for a wiring diagram that can be double-checked against them.

## Components purchased

| Component | Notes | Link |
|---|---|---|
| OSPTEK ESP32-P4C5 board (ESP32-P4X v3.2 + ESP32-C5) | Came with the screen + camera bundle | [github.com/osptek/devboard-esp32p4c5_module](https://github.com/osptek/devboard-esp32p4c5_module) |
| SC2336 24-pin MIPI-CSI camera | Bundle | [github.com/osptek/accessory-camera-mipi-sc2336](https://github.com/osptek/accessory-camera-mipi-sc2336) |
| OSPTEK 10.1 in LCD, 800×1280, MIPI-DSI, with driver/adapter board, 45-pin FPC | Bundle; JD9366TC driver/touch IC | [github.com/osptek/display-tft-10.1inch-800x1280](https://github.com/osptek/display-tft-10.1inch-800x1280) |
| reSpeaker Flex XMOS XVF3800 Linear-4 mic array | Split system: core board + separate linear mic array board joined by a 24-pin FPC cable; TPA3139D2 amp; no XIAO on board (headers soldered where an XIAO would go) | [seeedstudio.com/reSpeaker-Flex-XVF3800-Linear-4-p-6738](https://www.seeedstudio.com/reSpeaker-Flex-XVF3800-Linear-4-p-6738.html) |
| Adafruit MAX98357 I2S Class-D Amps — Stereo (dual board) | Two MAX98357A chips, one per channel | [learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp](https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp) |
| Two 3 W / 8 Ω speakers | One per MAX98357 terminal block (LEFT / RIGHT) | — (bundled; no separate vendor link on file) |
| Regulated 5 V, 3 A–4 A power supply | 3 A is adequate; 4 A is harmless but unnecessary | — (no vendor link on file) |

## Two corrections

These correct earlier assumptions in the research notes. They are stated here plainly so nobody reverts them.

### 1. Parallel audio IS correct — and necessary

One shared I2S1 bus, 48 kHz, 32-bit stereo slots, with the **XVF3800 as master and the P4 as slave** (see the clock-direction note in [PINOUTS.md](PINOUTS.md) §4.4 — the Flex firmware repo labels its I2S images "slave" and Seeed's own test sketch sets the host to master, but bench evidence from the MakerGuides Flex tutorial shows the XVF3800 driving BCLK/LRCK at 48 kHz; the safe bench order is P4-slave first, then check for clocks):

- BCLK GPIO27 and WS (LRCK) GPIO28 are **inputs** from the XVF3800; TX GPIO30 and RX GPIO29 are the P4's data lines.
- TX (GPIO30) fans out to **both** XVF3800 DATA0 (its AEC far-end reference) **and** MAX98357 DIN (stereo speakers).
- Without that reference, the XVF3800's AEC / barge-in degrades — the mic array cannot tell played-back audio from a voice. The fan-out is not a shortcut; it is what makes AEC work.
- Mic: XVF3800 DATA1 → P4 GPIO29.
- The 48 kHz bus rate is **not** the pipeline rate: the I2S firmware file is `respeaker_flex_i2s_l16k2ch_v1.0.4.bin` (linear geometry, 16 kHz pipeline, 2 channels), but the bus still runs at 48 kHz. Xiaozhi needs 16 kHz, so the P4 must resample 48 kHz ↔ 16 kHz (3:1 averaging on record, 1:2 interpolation on playback, per the MakerGuides tutorial).

### 2. The XIAO pads ARE a connection point

An earlier claim that the XIAO pads "aren't a connection point" was wrong. The XVF3800 is designed to host an XIAO ESP32-S3 soldered there; headers are soldered where an XIAO would go, so the pads are fully accessible and electrically the same nets as the J3 2×10 header.

- **J3 is preferred** for P4 wiring: standard 2.54 mm header, all signals including +5 V / SPI / VDDIO / GND in one connector, mechanically robust.
- The XIAO pads are usable and equivalent for the I2S/I2C nets (D6–D9 = DATA1/DATA0/LRCK/BCLK, D4/D5 = I2C SDA/SCL, D10 = MCLK).
- **NEVER wire both connectors to different P4 GPIOs** — same net means shorted GPIOs.
- **D2 IS the XVF3800 hardware reset on this board** (XIAO GPIO3, active low). An earlier note said D2 was a spare GPIO and no reset existed — that was true of the USB 4-mic array board and is wrong for the Flex. A host GPIO may drive D2 low to reset the XVF3800, but never hold it low at boot: GPIO3 is an ESP32-S3 strapping pin (JTAG source select). The Flex also has a physical RST button and a Boot button (hold at power-on = Safe Mode).

## Scope note: the bundle plugs together

The ESP32-P4C5, the LCD, the LCD driver/converter board, and the camera each have only one connection to plug into:

| From | To |
|---|---|
| LCD panel, 45-pin FPC | Adapter J1 |
| Adapter J2 (15-pin, labelled "CAMERA") | P4C5 J6 |
| SC2336 camera, 24-pin FPC | P4C5 J1 |

**Exception:** the adapter's J3 pads **do** need separate wiring — for software-controlled backlight and other optional pads. See [PINOUTS.md](PINOUTS.md) §3.3. The SC2336 is covered as a single-connection note in [PINOUTS.md](PINOUTS.md) §2, not a full pinout table.

## Sources

### Submodules (pinned commits)

| Repo | Commit | Path | Useful for |
|---|---|---|---|
| [osptek/devboard-esp32p4c5_module](https://github.com/osptek/devboard-esp32p4c5_module) | `20bc0556c04c3be807d747d33757eceb220cfb64` | `vendor/osptek-esp32p4c5` | P4C5 schematic V1.5 — the authoritative pinout; user guide; SC2336 spec and datasheet; board front/back images |
| [osptek/display-tft-10.1inch-800x1280](https://github.com/osptek/display-tft-10.1inch-800x1280) | `52a7344960dc2204e95c46bdbadd5bfa8ce9f7c2` | `vendor/osptek-display-10.1inch` | JD9366TC datasheet; panel datasheet; adapter schematic V1.1; IDF5/IDF6 JD9366 examples (incl. `esp_lcd_touch_jd9366`) |
| [osptek/accessory-camera-mipi-sc2336](https://github.com/osptek/accessory-camera-mipi-sc2336) | `9f51a2187531e17b389faa72572a3316d6f6208d` | `vendor/osptek-camera-sc2336` | SC2336 camera module + demo; camera adapter schematic |
| [respeaker/reSpeaker_XVF3800_USB_4MIC_ARRAY](https://github.com/respeaker/reSpeaker_XVF3800_USB_4MIC_ARRAY) | `c410f94ba366ebb7eab0db27d8f309b072d8a203` | `vendor/respeaker-xvf3800` | ⚠ **Wrong board's repo — swap pending.** This is the USB 4-mic array's firmware repo, kept for now because the connector used for GitHub pushes cannot create submodule gitlinks. The Flex firmware lives in [respeaker/reSpeaker_Flex](https://github.com/respeaker/reSpeaker_Flex) (`xmos_firmwares/i2s/v1.0.4/respeaker_flex_i2s_l16k2ch_v1.0.4.bin` for this build); swap the submodule with local git (see the note below) and do **not** flash any USB-array firmware onto the Flex. |
| [78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32) | `64fce182127080bcb7854c13206dc37a60ccd217` | `vendor/xiaozhi-esp32` | Xiaozhi firmware; custom-board guide (`docs/custom-board.md`); closest P4 boards (Waveshare P4 WiFi6 touch LCD, P4 Function EV board, Seeed XIAO ESP32-S3 + XVF3800) |
| [osptek/esp32-p4c5-core-board](https://github.com/osptek/esp32-p4c5-core-board) | `72eec71bc2dfc9ac94ae81fda6e32a6a10c31cca` | `vendor/osptek-esp32p4c5-core-board` | Core-module details (GPIO14–19, GPIO54) |
| [formatBCE/Respeaker-XVF3800-ESPHome-integration](https://github.com/formatBCE/Respeaker-XVF3800-ESPHome-integration) | `1840fd2bfe6df7c94f2f1b9e155f12d080bb5284` | `vendor/respeaker-xvf3800-esphome` | ESPHome XVF3800 config; the source that verified the 0x18 collision (AIC3104 on the host I2C bus via XIAO GPIO5/6 = J3-5/6) |

Deliberately **not** added as submodules: the Waveshare ESP32-P4 platform (referenced for its `16_video_lcd_display` example) and the xiaozhi forks [hairift/Riri-Boneka-v1.1-main](https://github.com/hairift/riri-boneka-v1.1-main) and [Liwuyuee/xiaozhi-esp32-local](https://github.com/liwuyuee/xiaozhi-esp32-local) — each is a single-README reference in the research repo, not a source this build depends on.

**Submodule / binary follow-ups (not in this PR):** the connector that pushes to GitHub handles text files only — it cannot create submodule gitlinks or upload binaries. So the `respeaker-xvf3800` submodule still points at the USB-array repo until someone swaps it with local git (`git submodule` remove/add of [respeaker/reSpeaker_Flex](https://github.com/respeaker/reSpeaker_Flex), then push from a PC), the `lm48511-datasheet.pdf` still sits in `sources/datasheets/` (wrong board's amp — the Flex amp is the TPA3139D2, linked below, no binary fetched yet), and `docs/images/xvf3800-pinout.jpg` / `xvf3800-gpio-sk.png` still show the USB-array board (the 20-pin header layout is identical — see [PINOUTS.md](PINOUTS.md) §4 — but the board is not). None of those change any pin or firmware fact in the documents; they are flagged here so nobody mistakes them for Flex sources.

### Direct sources — Adafruit MAX98357 learn guide (`sources/adafruit-max98357/`)

The amp has no vendor git repo, so the guide pages are copied here as text extractions (fetched 2026-12-06; source URL at the top of each file).

| File | Useful for |
|---|---|
| `overview.md` | What the MAX98357 is: I2S in, 3.2 W into 4 Ω at 5 V, no MCLK, 9 dB default gain |
| `pinouts-stereo.md` | Stereo board pins: Vin, GND, BCLK, LRC, DIN, LEFT/RIGHT outputs, "Close for 3V" jumper, gain jumpers |
| `pinouts-mono.md` | Mono board pins; GAIN (3/6/9/12/15 dB) and SD/MODE channel-select behaviour |
| `assembly.md` | Soldering the header and 3.5 mm terminal block |
| `i2s-audio-faq.md` | I2S audio FAQ (mostly Raspberry Pi / ALSA; limited relevance to ESP32) |
| `downloads.md` | Links to the EagleCAD PCB files, Fritzing parts, and schematic/fab prints (mono and stereo) |

### Direct sources — Seeed reSpeaker Flex wiki + product page (`sources/seeed-flex/`)

The board actually used in this build. See [`sources/seeed-flex/flex.md`](sources/seeed-flex/flex.md) for the sourced summary: split core + linear array on a 24-pin FPC, TPA3139D2 amp, 20-pin host header (same signals as the USB array's J3), XIAO D2 = reset, I2S firmware `respeaker_flex_i2s_l16k2ch_v1.0.4.bin` in [respeaker/reSpeaker_Flex](https://github.com/respeaker/reSpeaker_Flex), Safe Mode via the Boot button, and the I2S clock-direction conflict (Flex repo labels its I2S images "slave" and Seeed's test sketch sets the host to master; bench evidence says the XVF3800 drives the bus at 48 kHz — see [PINOUTS.md](PINOUTS.md) §4.4).

### Direct sources — Seeed reSpeaker XVF3800 USB array wiki + product page (`sources/seeed-xvf3800/`) — superseded, retained for comparison

These document the **wrong board** (the USB 4-mic array, p-6488) and are kept only because the 20-pin host header on that board carries the same XMOS signals as the Flex header — the comparison is what proved the header identical. Do not use them for firmware, amp, buttons, LEDs, or XIAO D2: all of those differ on the Flex.

| File | Useful for |
|---|---|
| `xvf3800-introduction.md` | Hardware overview (XMOS XVF3800, TLV320AIC3104, LM48511, 12× WS2812), pinout/GPIO table, Safe Mode, DFU flashing, USB vs I2S firmware, Python control |
| `xiao-i2s.md` | I2S loopback test sketch (XIAO ESP32-S3, 16 kHz stereo 32-bit) — validates the I2S link |
| `xiaozhi.md` | Flashing I2S firmware; Seeed's Xiaozhi port (shared I2C bus, 0x2C probe, I2C GPIO5/6 on XIAO) — the closest prior art to this project's Xiaozhi board |
| `muse-gadget.md` | Muse Gadget on XVF3800 + XIAO ESP32-S3; confirms the exact I2S firmware file `respeaker_xvf3800_i2s_slave_v1.0.9_16k.bin` and ESP-IDF v6.0.3 |
| `home-assistant.md` | ESPHome / Home Assistant voice setup; the XVF3800 needs a 12.288 MHz MCLK but ESPHome cannot generate it, so a special firmware makes the XVF3800 the I2S master — the source that verified the 0x18 AIC3104 collision via the formatBCE config |
| `product-page.md` | Product page (price was $54.90 at fetch): 4-mic array, 5 m pickup, AEC/beamforming/DoA |

### Direct sources — datasheets (`sources/datasheets/`)

| File | Useful for |
|---|---|
| `esp32-p4-series-datasheet-v0.7.pdf` | ESP32-P4 series datasheet, pre-release v0.7: pin functions, strapping, electrical specs |
| `tlv320aic3104-datasheet.pdf` | TLV320AIC3104 Rev. G: the XVF3800 board's audio codec — the chip at I2C 0x18 behind the dormant address collision |
| `lm48511-datasheet.pdf` | LM48511 Rev. K (SNAS416K): the **USB-array** board's 3 W mono Class-D amp with boost converter — **wrong board, retained file; the Flex amp is the TPA3139D2 (row below)** |
| `tpa3139d2-datasheet` (pointer only, no binary yet) | [TPA3139D2 datasheet, TI SLOS810A](https://www.ti.com/lit/ds/symlink/tpa3139d2.pdf) | The Flex board's amp: 10-W stereo Class-D, 3.5–14.4 V. Only one speaker is brought out on the Flex (2-pin JST), so it drives one speaker in practice; whether it is wired PBTL or single-channel BTL is UNVERIFIED (no Flex schematic published). |
| `sy7200a-datasheet.pdf` | SY7200A Rev. 1.0: display backlight boost LED driver — EN/PWM dimming input, 20 kHz–1 MHz dimming range (validates 25 kHz LEDC PWM on GPIO20) |
| `xvf3800-datasheet-v3.2.1.md` | **Text extraction, not the binary PDF** (see note below). Full v3.2.1 content: voice pipeline, 60-pin QF60B pin table, MCLK internal vs external, I2S slave timing, I2C address 0x2C, boot modes, DFU, package |

**XVF3800 datasheet — why text, not PDF:** the binary PDF could not be fetched from Mouser on 2026-12-06 — curl timed out, and Mouser returned an identical HTML/JavaScript bot-check page instead of a PDF. The text in `xvf3800-datasheet-v3.2.1.md` was extracted from the same PDF via the browser fetch service (all 33 pages; figures omitted, tables reproduced). **Re-fetch the binary PDF from [mouser.ca/datasheet/3/1223/1/XVF3800_Device_Datasheet_3_2_1.pdf](https://www.mouser.ca/datasheet/3/1223/1/XVF3800_Device_Datasheet_3_2_1.pdf) when a non-blocked network is available and swap it in for the `.md`.**

### Direct sources — Espressif docs, pointers (`sources/espressif/`)

| File | Useful for |
|---|---|
| `esp-idf-v6.0.2-i2s-esp32-p4.md` | I2S driver API for ESP32-P4 (three I2S peripherals; I2S1 is this project's bus) |
| `esptool-boot-mode-esp32-p4.md` | Boot-mode / strapping pins GPIO34–38 (GPIO35 must stay high) and download mode |

### Reference images (`docs/images/`)

Copied into this repo (not left inside submodules) so they render in the GitHub README. All verified as image bytes on 2026-12-06.

| File | What it shows |
|---|---|
| `esp32-p4c5-board-front.png` | P4C5 board front, labelled ports |
| `esp32-p4c5-board-back.png` | P4C5 board back |
| `xvf3800-pinout.jpg` | XVF3800 J3 pinout (Seeed wiki pinout photo) |
| `xvf3800-gpio-sk.png` | XVF3800 GPIO / silkscreen diagram |
| `display-adapter-board-schematic.jpg` | BT006 display adapter board schematic (render) |
| `display-adapter-board-photo-bt008.png` | BT008 adapter board photo (the clearest adapter photo in the display submodule) |
| `max98357-stereo-pinout.jpg` | Dual MAX98357A stereo board, front and back |
| `sc2336-camera-module-pinout-chapter-3.png` | SC2336 camera module mechanical drawing + 24-pin table, rendered from the camera spec PDF Ch. 3 |

### Not duplicated here

Files already inside the submodules are **not** duplicated under `sources/` — see [`sources/datasheets/IN-SUBMODULES.md`](sources/datasheets/IN-SUBMODULES.md) for the pointer list (P4C5 schematic V1.5, SC2336 datasheet, JD9366TC datasheet, adapter schematics, XVF3800 firmware). Full detail on every direct source is in [`sources/SOURCES.md`](sources/SOURCES.md).

## Clone

```bash
git clone --recurse-submodules https://github.com/alexmi256/esp32-p4c5-ai-assistant-sources.git
cd esp32-p4c5-ai-assistant-sources
git submodule update --init --recursive
```

## Pointers

- **[PINOUTS.md](PINOUTS.md)** — pin-by-pin tables (§1 P4C5 headers, §2 SC2336 single-connection note, §3 LCD + adapter, §4 reSpeaker Flex 20-pin header, XIAO pads, and 24-pin FPC mic interface, §5 MAX98357, §6 speakers + power) and reference images.
- **[sources/SOURCES.md](sources/SOURCES.md)** — index of every direct source in this repo, with sizes and what each file is useful for.
- **Research repo (local-only, NOT included here):** `~/workspace/esp32-ai-assistant` — wiring guide, draft Xiaozhi board port, and the pinout audits. Path only; it is not part of this repo.

## Key wiring verdicts (brief)

- I2S1 shared bus, **XVF3800 master, P4 slave, 48 kHz, 32-bit stereo**: BCLK GPIO27 (in), WS GPIO28 (in), TX GPIO30 (out), RX GPIO29 (in). P4 resamples 48 kHz ↔ 16 kHz for Xiaozhi. Clock direction is bench-verified by the MakerGuides Flex tutorial but conflicts with the Flex firmware repo's "slave" label — confirm on the bench (P4 slave first; BCLK/LRCK must be present on the bus).
- TX GPIO30 fans out to XVF3800 DATA0 (AEC reference) and MAX98357 DIN; mic XVF3800 DATA1 → GPIO29.
- MCLK (Flex header pin 1): **an output from the XVF3800 — do not drive it from the P4.** Frequency UNVERIFIED (12.288 MHz inferred from 48 kHz × 256).
- XVF3800 reset exists on this board: XIAO D2 pad (GPIO3, active low, never held low at boot) or the RST button. Safe Mode: hold the **Boot** button while powering on (there is no Mute button on the Flex).
- Shared I2C GPIO7 SDA / GPIO8 SCL: touch 0x68, XVF3800 0x2C, camera 0x30; 0x18 is a dormant ES8311 + AIC3104 collision — never address 0x18.
- Flex onboard amp (TPA3139D2) drives **one** speaker only via its JST connector, so the dual MAX98357 is still needed for two-speaker stereo. The 3.5 mm jack mutes the JST speaker when both are connected.
- Backlight: GPIO20 designated (25 kHz LEDC PWM via SY7200 EN); GPIO23 is an alternative only if the firmware pin changes too.
- Touch: JD9366TC in-cell, I2C 0x68, polled — TP_INT is 1.8 V into a 2.475 V VIH input, never use as an interrupt.
- Power: one regulated 5 V / 3 A supply, three separate feeds (P4C5 USB-C, Flex USB-C, MAX98357 VIN direct) — never via the P4C5 header 5 V pins. The Flex also has a 12 V terminal (P1 priority) for full 10 W speaker output, usable alongside USB-C for data.
- VIN_5V is J2/J4 pins 1–2; GND is pins 3–4. (An earlier guide said pins 2–3 — that shorts 5 V to GND. Do not use any copy that says pins 2–3.)
