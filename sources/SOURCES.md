# Sources index

Everything under `sources/` and `docs/images/` in this repo, fetched or
copied on **2026-12-06**. Submodules (OSPTEK boards, reSpeaker firmware,
xiaozhi) are added separately by the coordinator and are not listed here,
except where a file points into them (see
`sources/datasheets/IN-SUBMODULES.md`).

Web-page files are text extractions of the live page on 2026-12-06, with the
source URL at the top of each file; images, videos and interactive elements
are not included — open the source URL for the full page. PDFs were verified
to start with `%PDF` and to open with the expected title/page count, except
the XVF3800 datasheet (see below).

## Adafruit MAX98357 learn guide — `sources/adafruit-max98357/`

The amp has no vendor git repo, so the guide pages are copied here as text.

| File | Source URL | Size | Useful for |
| --- | --- | --- | --- |
| `overview.md` | https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/overview | 5,525 B | What the MAX98357 is: I2S in, 3.2 W into 4 Ω at 5 V, no MCLK, 9 dB default gain, bridge-tied outputs drive speakers directly |
| `pinouts-stereo.md` | https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/pinouts-stereo | 6,506 B | Stereo board pins: Vin, GND, BCLK, LRC, DIN, LEFT/RIGHT outputs, "Close for 3V" jumper, gain jumpers; output power table |
| `pinouts-mono.md` | https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/pinouts | 6,535 B | Mono board pins; GAIN (3/6/9/12/15 dB) and SD/MODE channel-select behaviour |
| `assembly.md` | https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/assembly | 3,302 B | Soldering the header and 3.5 mm terminal block |
| `i2s-audio-faq.md` | https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/i2s-audio-faq | 4,700 B | I2S audio FAQ (mostly Raspberry Pi / ALSA; limited relevance to ESP32) |
| `downloads.md` | https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/downloads | 3,447 B | Links to the EagleCAD PCB files on GitHub, Fritzing parts, and schematic/fab prints (mono and stereo) |

## Seeed reSpeaker Flex wiki + product page — `sources/seeed-flex/`

The board actually used in this build. The Flex wiki's pinout tables
are images, not text, so this folder holds a sourced summary rather
than full page extractions.

| File | Source URL | Size | Useful for |
| --- | --- | --- | --- |
| `flex.md` | https://wiki.seeedstudio.com/respeaker_flex_introduction/ , https://wiki.seeedstudio.com/respeaker_flex_xiao_introduction/ , https://github.com/respeaker/reSpeaker_Flex , https://www.makerguides.com/voice-assistant-respeaker-flex-xvf3800-and-xiao-esp32s3/ | 7,289 B | Split core + linear array, 20-pin header (`U1`), XIAO D2 = reset, I2S firmware `respeaker_flex_i2s_l16k2ch_v1.0.4.bin`, clock-direction & rate findings (XVF3800 master across I2S images; 24.576 MHz MCLK out; `16 kHz` / `1.024 MHz` BCLK measured on `l48k2ch` in Flex issue #2 vs `48 kHz` on factory Circular units), TPA3139D2 amp, 12 V terminal, Boot-button Safe Mode, no LED ring / no Mute button |

## Datasheets — `sources/datasheets/`

| File | Source URL / origin | Size | Useful for |
| --- | --- | --- | --- |
| `xvf3800-datasheet-v3.2.1.md` | https://www.mouser.ca/datasheet/3/1223/1/XVF3800_Device_Datasheet_3_2_1.pdf | 39,035 B | **Text extraction, not the binary PDF** (see note below). Full v3.2.1 content: voice pipeline, 60-pin QF60B pin table, MCLK/internal vs external, I2S slave timing, I2C address 0x2C, boot modes, DFU, package |
| `esp32-p4-series-datasheet-v0.7.pdf` | https://www.espressif.com/sites/default/files/documentation/esp32-p4_datasheet_en.pdf (same document as the Mouser link in the research repo) | 1,576,185 B, 102 pp, %PDF verified | ESP32-P4 series datasheet, pre-release v0.7 (updated 2026-07-14): current v3.x series datasheet covering `ESP32-P4NRW16X` / `ESP32-P4NRW32X` (pin functions, strapping, electrical specs; distinct from Espressif's older EOL chip-revision-v1.3 datasheet line) |
| `tlv320aic3104-datasheet.pdf` | https://www.ti.com/lit/ds/symlink/tlv320aic3104.pdf (TI) | 3,189,462 B, 103 pp, %PDF verified | TLV320AIC3104 Rev. G (SLAS510G, Feb 2021): the XVF3800 board's audio codec — the chip at I2C 0x18 behind the dormant address collision |
| `tpa3139d2.pdf` | https://www.ti.com/lit/ds/symlink/tpa3139d2.pdf (TI, SLOS810A) | 3,189,892 B, 41 pp, %PDF verified | TPA3139D2: the Flex board's amp — 10-W stereo Class-D, 3.5–14.4 V. Only one speaker is brought out on the Flex, so it drives one speaker in practice; PBTL vs single-channel BTL is UNVERIFIED (no Flex schematic published) |
| `sy7200a-datasheet.pdf` | https://assets.hkeqgoo.com/products/silergy/sy7200aabc/documents/sy7200aabc_datasheet.pdf (Silergy via distributor mirror) | 609,968 B, 10 pp, %PDF verified | SY7200A Rev. 1.0: display backlight boost LED driver — EN/PWM dimming input, 20 kHz–1 MHz dimming range (validates 25 kHz LEDC PWM on GPIO20) |
| `IN-SUBMODULES.md` | Local pointer file | 2,687 B | Large PDFs NOT duplicated here because they ride inside the submodules: P4C5 schematic V1.5, SC2336 datasheet, JD9366TC datasheet, adapter schematics, XVF3800 firmware |

### XVF3800 datasheet — why text, not PDF

Direct download of the v3.2.1 PDF failed from this network: curl to
mouser.ca timed out (exit 28, 120 s), and curl to mouser.ca / mouser.com /
my.mouser.com all returned the identical 13,897-byte HTML/JavaScript
bot-check page instead of a PDF. The text in
`xvf3800-datasheet-v3.2.1.md` was extracted from the same PDF via the
browser fetch service on 2026-12-06 (all 33 pages; figures omitted, tables
reproduced). One extraction ambiguity is flagged inside the file (LED_G pin
57 vs 58 — the pin table says 58). Re-fetch the binary PDF from the source
URL when a non-blocked network is available and replace the `.md` with it.

## Espressif docs (pointers, not downloads) — `sources/espressif/`

| File | Source URL | Size | Useful for |
| --- | --- | --- | --- |
| `esp-idf-v6.0.2-i2s-esp32-p4.md` | https://docs.espressif.com/projects/esp-idf/en/v6.0.2/esp32p4/api-reference/peripherals/i2s.html (HTTP 200 on 2026-12-06) | 2,097 B | I2S driver API for ESP32-P4 (three I2S peripherals; I2S1 is this project's bus) |
| `esptool-boot-mode-esp32-p4.md` | https://docs.espressif.com/projects/esptool/en/latest/esp32p4/advanced-topics/boot-mode-selection.html (HTTP 200 on 2026-12-06) | 2,062 B | Boot-mode / strapping pins GPIO34–38 (GPIO35 must stay high) and download mode |

## Reference images — `docs/images/`

Copied into this repo (not left inside submodules) so they render in the
GitHub README. All verified as image bytes on 2026-12-06.

| File | Local origin | Size | What it shows |
| --- | --- | --- | --- |
| `esp32-p4c5-board-front.png` | `~/workspace/esp32-ai-assistant/vendor/osptek-esp32p4c5/images/board-front_en.png` | 294,427 B, PNG 744×571 | P4C5 board front, labelled ports |
| `esp32-p4c5-board-back.png` | `~/workspace/esp32-ai-assistant/vendor/osptek-esp32p4c5/images/board-back_en.png` | 153,612 B, PNG 429×433 | P4C5 board back |
| `header_pinout.jpg` | https://files.seeedstudio.com/wiki/reSpeaker_flex/header_pinout.jpg | 392,838 B, JPEG 1400×822 | Flex core board: 20-pin header with XMOS GPIO labels, XIAO pads with I2S/I2C labels, SPEAKER JST, 12 V terminal |
| `pinheader_1.png` | https://files.seeedstudio.com/wiki/reSpeaker_flex/pinheader_1.png | 93,901 B, PNG 1335×591 | Flex 20-pin header schematic snippet (U1): MCLK/LRCK/DATA0/DATA1/DATA2, I2C SDA/SCL with 4.7 kΩ pull-ups to VDDIO, SPI, 5 V in |
| `pinheader_2.jpg` | https://files.seeedstudio.com/wiki/reSpeaker_flex/pinheader_2.jpg | 231,490 B, JPEG 1400×606 | Flex core board overview with the 20-pin header highlighted |
| `display-adapter-board-schematic.jpg` | `~/workspace/esp32-ai-assistant/vendor/osptek-display-10.1inch/versions/YDP1010BT006-V1/adapter/adapter-board-schematic.jpg` | 324,883 B, JPEG 1750×931 | BT006 display adapter board schematic (render) |
| `display-adapter-board-photo-bt008.png` | `~/workspace/esp32-ai-assistant/vendor/osptek-display-10.1inch/versions/YDP1010BT008-V1/adapter/未标题-1.png` | 458,836 B, PNG 800×800 | BT008 adapter board photo (the clearest adapter photo in the display submodule; the BT006 folder has no board photo, only the schematic JPG above) |
| `max98357-stereo-pinout.jpg` | Adafruit learn guide, Pinouts–Stereo page image: https://cdn-learn.adafruit.com/assets/assets/000/145/947/medium800/adafruit_products_double.jpg | 151,719 B, JPEG 800×325 | Dual MAX98357A stereo board, front and back: Vin/BCLK/DIN/LRC/GAIN pins, LEFT/RIGHT terminal blocks, gain jumpers. Visually verified 2026-12-06. |
| `sc2336-camera-module-pinout-chapter-3.png` | Rendered from `~/workspace/esp32-ai-assistant/vendor/osptek-esp32p4c5/docs/ESP32-P4-Camera_Spec.pdf`, p. 3 (Ch. 3, 机械结构及 PIN 定义), 200 dpi, rotated upright | 247,437 B, PNG 2339×1654 | SC2336 camera module mechanical drawing + 24-pin table (MIPI lanes, MCLK pin 14, RST 17, SDA/SCL 20/21, AVDD 2.8 V pins 23/24), top/bottom/side views. Visually verified upright and legible 2026-12-06. |

## Gaps / open items

- **XVF3800 datasheet binary PDF** — not in the repo; text extraction only
  (see note above). Re-fetch from the Mouser URL when possible.
- No other gaps: the two image gaps from the inventory draft (MAX98357
  stereo pinout image, SC2336 camera pinout figure) are both resolved above.

## Why each submodule is included — and what it proved (2026-12-06)

Every submodule below is a *source*, not a build dependency — nothing in
the Xiaozhi port consumes them at build time. Each one is here because it
proved something the design rests on. Findings are from the repos'
contents plus their open/closed GitHub issues, searched 2026-12-06.

- **osptek/devboard-esp32p4c5_module** — the carrier/dev board itself:
  schematic V1.5 (the authoritative J2/J4 pinout), user guide, C5
  firmware binary, camera spec. Proved VIN_5V = J2/J4 pins 1–2 (the
  earlier pins 2–3 reading was a short-circuit hazard), the `J4-6` = `+3V3` / `J4-8` = `GPIO54` assignment, the `GPIO54` RESET tie (`C5CHIP_PU` via `0R R28` to `U10` 4B1 / `ESP_RST`, plus `R54`/`R55` `0R` `C5_BOOT` links), and the S1/J6/J9 layout.
  Its issues: none exist.
- **osptek/display-tft-10.1inch-800x1280** — JD9366TC datasheet, panel
  datasheet, adapter schematic V1.1, IDF5/IDF6 JD9366 examples (incl.
  `esp_lcd_touch_jd9366`). Proved touch is in-cell TDDI on the same
  45-pin FPC (no separate touch chip), `TP_INT` reads ~1.6–1.8 V idle
  (`R10` 10 kΩ pull-down at `TP_INT`, with `R9` 10 kΩ in series to
  `J3-2 TP_INTo` — not a voltage divider), and backlight PWM is valid
  on the SY7200 EN input. Its issues: none exist.
- **osptek/accessory-camera-mipi-sc2336** — camera module + demo, adapter
  schematic. The camera is a single-connection note in this build (24P
  FPC → P4C5 J1). Its issues: none exist.
- **respeaker/reSpeaker_Flex** — the Flex firmware repo: the `l16k2ch`
  binary for this build, the `xmos_firmwares` changelog, `python_control`.
  Proved the firmware inventory and that all I2S images are master-mode.
  Its issues settled the two biggest numbers in this project — Flex #2
  (OPEN): all I2S images are XVF3800-master, MCLK is a 24.576 MHz
  *output* (measured 24,576,020 Hz), and the `l48k2ch` bus **measures
  16 kHz** (BCLK 1.024 MHz, LRCK 16 kHz), contradicting the "48k" name
  and the earlier "bus fixed at 48 kHz" claim. Flex #1 (CLOSED): "all
  the available firmwares are already set to I2S Master mode by
  default."
- **alexmi256/xiaozhi-esp32** (`osptek-p4c5` branch, forked from `78/xiaozhi-esp32`) — the firmware to run: custom-board guide, the
  Seeed XIAO XVF3800 `NoAudioCodec` pattern the draft board copies, and
  the closest P4 boards (Waveshare P4 WiFi6 touch LCD). Its issues:
  #1802 (OPEN) boot log proves the P4↔C5 SDIO pins (GPIO14–17 = D0–D3,
  18 CLK, 19 CMD, 54 slave reset — WTP4C5 board, not Osptek) and the
  version-matching rule (host and slave esp-hosted major.minor must
  match; confirmed on our unit's 2026-12-12 `/dev/ttyACM0` boot logs,
  where `esp_hosted 2.13.x` from `^2.12.11` warned against the factory
  C5 `ESP-Hosted_v2.12.9` / protocol `2.12.x`, the temporary `~2.12.9`
  pin in `alexmi256/xiaozhi-esp32#3` removed the warning, and
  `alexmi256/xiaozhi-esp32#4` removed the pin after reflashing the C5 to
  **2.13.1** — the 2.13.1 pair negotiates transport size (`1536`) with no
  version-mismatch or transport-size warnings; the earlier Stage 1.2
  bench verified persistent Wi-Fi and multi-turn on-board
  `ES8311`/`NS4150` voice dialogue);
  #1987 (OPEN) Wi-Fi crash fixed by re-flashing the hosted component;
  #2298 (OPEN, fixed on main 2026-10-10) NoAudioCodec macro bug that
  only bites 16-bit configs — our 32-bit-slot design is the safe path.
- **osptek/esp32-p4c5-core-board** — the 25×25 mm stamp-hole core module
  soldered onto the carrier (P4 + C5 + flash + PSRAM): pin-definition
  page, SchLib/PcbLib, 3D STEP, `c5-p4-connection.png`, Core User Guide
  (p. 10). Proved the module/carrier split — `GPIO14–19` are *absent*
  from the module's edge pinout and documented as internal P4↔C5 SDIO
  (`D0–D3, CLK, CMD`), `P4 GPIO6` is internally wired to `C5 GPIO2`, and
  `GPIO54` is `C5CHIP_PU` (and in the edge table). Stage 1.1 boot capture
  on our unit (2026-12-12) verified `ESP32-P4` rev `v3.2`, 32 MB PSRAM
  @ 200 MHz, **16 MB Boya SPI flash** (`spi_flash: Detected boya flash chip`),
  and C5 `ESP-Hosted_v2.12.9` (`2.12.0`, `Identified slave [esp32c5]`,
  `TRANSPORT_TX_ACTIVE`) in the Stage 1.1 capture; the C5 was later
  reflashed to **2.13.1** (see `alexmi256/xiaozhi-esp32#4`). Its only issue (#1,
  OPEN, unanswered) asks whether Osptek C5 units ship with firmware at
  all.
- **formatBCE/Respeaker-ESPHome-integration** (swapped in by PR #4, was
  the frozen `Respeaker-XVF3800-ESPHome-integration` @1840fd2) — the
  only independent, working host-side implementation of the XVF3800.
  Proved the 0x18 collision (`aic3104` component hardcodes I2C 0x18;
  host I2C on XIAO GPIO5/6 = 20-pin header `U1` pins 5–6; XVF3800 at 0x2C), the host as I2S
  secondary (48 kHz mic, `i2s_mode: secondary`), and no host MCLK (the
  MCLK pin is commented out). New in this repo vs the frozen one: v1.1.0
  master-48k firmware and the `decimator` component (48→16 kHz, keeps
  1 frame of 3, no filter — with a note that the stock resampler cuts
  4–7.5 kHz). Its issues: #118 (CLOSED) — Seeed ships a *slave* 1.0.9
  image at the factory, which explains silent capture (no wake word,
  speaker writes 0 bytes, I2C still works); #92 (CLOSED) — 32-bit I2S
  slots are mandatory ("the XMOS chip clocks I2S with 32-bit slots, so
  the link has to be 32 bit"); #94 (OPEN) — the v1.1.0 auto-update path
  bricked a Respeaker Lite, a caution on auto-DFU. Still written
  against the USB 4-mic array — **zero Flex coverage in its issues**.
- **Not a submodule — Wkstr/Respeaker-Flex-ESPHome-integration**
  (https://github.com/Wkstr/Respeaker-Flex-ESPHome-integration) — the
  only Flex-specific ESPHome integration found; recorded as a reference
  only, same treatment as the Waveshare platform. Its README's
  Flex-vs-array differences table and the X0D30 = amp SD/FAULT warning
  ("writing it as a mute would damage the amplifier") are directly
  relevant. In `reSpeaker_Flex` Issue #2, `@linkedupbits` posted the
  oscilloscope/logic measurements (`24,576,020 Hz` MCLK out, `1.024 MHz`
  BCLK, `16 kHz` LRCK on `l48k2ch_v1.0.4`), and `@Wkstr` (author of
  `Respeaker-Flex-ESPHome-integration`) posted the follow-up clock and
  firmware breakdown.

**Still unanswered / pending bench verification:** Flex 20-pin header (`U1`) pin 18 (`X1D34`, `GPI2` vs `I2S_DATA2`) function; TPA3139D2 PBTL vs single-channel BTL; 5 V vs 12 V for 3 W / 8 Ω through the Flex amp; Flex XIAO `D1` (`GPIO2` — labelled `XIAO_D1` in `header_pinout.jpg`, omitted from 4-pin header, no documented on-board connection); which XVF3800 pin the `D2` reset line lands on (and `XIAO_D2` continuity / `U1-11 VDDIO` voltage / unloaded `5.0 V` supply & bench current — skipped in Stage 3A `#20`, no multimeter on hand); dedicated **5 V / 3 A 3-feed PSU harness + star ground + full-loudness stereo rail stability** and combined Stage 3C (`#22`) P4 + Flex + MAX98357 shared-bus slave-mode integration (Stage 3B `#21` verified isolated Dual MAX98357A 32-bit `16.000 kHz` / `1.024 MHz` BCLK stereo playback via `bench/max98357_stereo_test` on 2026-12-13 with Flex unplugged, capped `-18.0 dBFS`, LCD/camera detached, temporary `VIN` from `J2-1`); Flex factory firmware on no-XIAO units; direct `U1-1 MCLK` scope probe on this unit (Stage 3A `#20` verified on bench 2026-12-13 via passive P4 `PCNT` probe `bench/i2s_clock_probe`: `respeaker_flex_i2s_l16k2ch_v1.0.4.bin` runs with **XVF3800 as I2S master** at **`16.000 kHz` LRCK / `1.0240 MHz` BCLK**, `64×` 32-bit stereo slots — no resampling needed for XiaoZhi — and confirmed physical `U1` DIP orientation); header 5 V / 3.3 V max current; panel part number (`YDP1010BT006-V1` assumed from dimensions) and `300 s` idle screen-off (`0%`) / post-`0%`-sleep wake cycle (Stage 2.1 & 2.2 verified on bench 2026-12-13: adapter `U1` top-marking `HYHNB` → `SY7200AABC`/`SY7200A`, `25 kHz` LEDC PWM `0%`–`100%` dimming with no visible flicker or audible coil whine, `60 s` idle dimming, and reliable `JD9366TC` touch recovery across 4 warm P4 resets with `J3-5` unwired); `J1` pin 24 voltage under load (`AVDD2V8` vs `3V0`); and whether the C5 ESP-Hosted firmware (`2.13.1` now, factory `2.12.9`) drives `C5 GPIO2` (shared with `P4 GPIO6` / `TP_RST` — deferred because `J3-5` is left unwired).
