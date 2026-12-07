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
| `flex.md` | https://wiki.seeedstudio.com/respeaker_flex_introduction/ , https://wiki.seeedstudio.com/respeaker_flex_xiao_introduction/ , https://github.com/respeaker/reSpeaker_Flex , https://www.makerguides.com/voice-assistant-respeaker-flex-xvf3800-and-xiao-esp32s3/ | — | Split core + linear array, 20-pin header, XIAO D2 = reset, I2S firmware `respeaker_flex_i2s_l16k2ch_v1.0.4.bin`, clock-direction conflict (repo "slave" label vs bench evidence for XVF3800 master @ 48 kHz), TPA3139D2 amp, 12 V terminal, Boot-button Safe Mode, no LED ring / no Mute button |

## Seeed reSpeaker XVF3800 USB array wiki + product page — `sources/seeed-xvf3800/` — superseded, retained for comparison

These document the **wrong board** (USB 4-mic array, p-6488). Kept only
because the 20-pin host header on that board carries the same XMOS
signals as the Flex header. Do not use them for firmware, amp, buttons,
LEDs, or XIAO D2.

| File | Source URL | Size | Useful for |
| --- | --- | --- | --- |
| `xvf3800-introduction.md` | https://wiki.seeedstudio.com/respeaker_xvf3800_introduction/ | 34,341 B | Hardware overview (XMOS XVF3800, TLV320AIC3104, LM48511, 12× WS2812), pinout/GPIO table, Safe Mode, DFU flashing with dfu-util, USB vs I2S firmware, Python control |
| `xiao-i2s.md` | https://wiki.seeedstudio.com/respeaker_xvf3800_xiao_i2s/ | 6,648 B | I2S loopback test sketch (XIAO ESP32S3, 16 kHz stereo 32-bit, BCK 8 / WS 7 / TX 44 / RX 43) — validates the I2S link |
| `xiaozhi.md` | https://wiki.seeedstudio.com/respeaker_xvf_3800_xiaozhi/ | 10,987 B | Flashing I2S firmware, Seeed's Xiaozhi port (shared I2C bus, 0x2C probe, I2C GPIO5/6 on XIAO), build/flash/network setup — the closest prior art to this project's Xiaozhi board |
| `muse-gadget.md` | https://wiki.seeedstudio.com/respeaker_xvf3800_muse_gadget/ | 13,145 B | Muse Gadget on XVF3800 + XIAO ESP32S3; confirms the exact I2S firmware file `respeaker_xvf3800_i2s_slave_v1.0.9_16k.bin` and ESP-IDF v6.0.3 |
| `home-assistant.md` | https://wiki.seeedstudio.com/respeaker_xvf3800_xiao_home_assistant/ | 46,512 B | ESPHome / Home Assistant voice setup; key note: the XVF3800 needs a 12.288 MHz MCLK but ESPHome cannot generate it, so a special firmware makes the XVF3800 the I2S master; full ESPHome YAML walkthrough (I2C GPIO5/6) — the source that verified the 0x18 AIC3104 collision via the formatBCE config |
| `product-page.md` | https://www.seeedstudio.com/ReSpeaker-XVF3800-USB-Mic-Array-p-6488.html | 20,806 B | Product page (price was $54.90 at fetch): 4-mic array, 5 m pickup, AEC/beamforming/DoA, use cases; FAQ |

## Datasheets — `sources/datasheets/`

| File | Source URL / origin | Size | Useful for |
| --- | --- | --- | --- |
| `xvf3800-datasheet-v3.2.1.md` | https://www.mouser.ca/datasheet/3/1223/1/XVF3800_Device_Datasheet_3_2_1.pdf | 39,035 B | **Text extraction, not the binary PDF** (see note below). Full v3.2.1 content: voice pipeline, 60-pin QF60B pin table, MCLK/internal vs external, I2S slave timing, I2C address 0x2C, boot modes, DFU, package |
| `esp32-p4-series-datasheet-v0.7.pdf` | https://www.espressif.com/sites/default/files/documentation/esp32-p4_datasheet_en.pdf (same document as the Mouser link in the research repo) | 1,576,185 B, 102 pp, %PDF verified | ESP32-P4 series datasheet, pre-release v0.7: pin functions, strapping, electrical specs |
| `tlv320aic3104-datasheet.pdf` | https://www.ti.com/lit/ds/symlink/tlv320aic3104.pdf (TI) | 3,189,462 B, 103 pp, %PDF verified | TLV320AIC3104 Rev. G (SLAS510G, Feb 2021): the XVF3800 board's audio codec — the chip at I2C 0x18 behind the dormant address collision |
| `lm48511-datasheet.pdf` | https://www.ti.com/lit/ds/symlink/lm48511.pdf (TI) | 690,569 B, 28 pp, %PDF verified | LM48511 Rev. K (SNAS416K, Nov 2019): the **USB-array** board's 3 W mono Class-D amp — **wrong board, retained file; the Flex amp is the TPA3139D2 (pointer row below)** |
| `tpa3139d2-datasheet` (pointer only, no binary yet) | https://www.ti.com/lit/ds/symlink/tpa3139d2.pdf (TI, SLOS810A) | — | The Flex board's amp: 10-W stereo Class-D, 3.5–14.4 V. Only one speaker is brought out on the Flex, so it drives one speaker in practice; PBTL vs single-channel BTL is UNVERIFIED (no Flex schematic published) |
| `sy7200a-datasheet.pdf` | https://assets.hkeqgoo.com/products/silergy/sy7200aabc/documents/sy7200aabc_datasheet.pdf (Silergy via distributor mirror) | 609,968 B, 10 pp, %PDF verified | SY7200A Rev. 1.0: display backlight boost LED driver — EN/PWM dimming input, 20 kHz–1 MHz dimming range (validates 25 kHz LEDC PWM on GPIO20) |
| `IN-SUBMODULES.md` | Local pointer file | 2,755 B | Large PDFs NOT duplicated here because they ride inside the submodules: P4C5 schematic V1.5, SC2336 datasheet, JD9366TC datasheet, adapter schematics, XVF3800 firmware |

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
| `esp-idf-v6.0.2-i2s-esp32-p4.md` | https://docs.espressif.com/projects/esp-idf/en/v6.0.2/esp32p4/api-reference/peripherals/i2s.html (HTTP 200 on 2026-12-06) | 1,680 B | I2S driver API for ESP32-P4 (three I2S peripherals; I2S1 is this project's bus) |
| `esptool-boot-mode-esp32-p4.md` | https://docs.espressif.com/projects/esptool/en/latest/esp32p4/advanced-topics/boot-mode-selection.html (HTTP 200 on 2026-12-06) | 1,461 B | Boot-mode / strapping pins GPIO34–38 (GPIO35 must stay high) and download mode |

## Reference images — `docs/images/`

Copied into this repo (not left inside submodules) so they render in the
GitHub README. All verified as image bytes on 2026-12-06.

| File | Local origin | Size | What it shows |
| --- | --- | --- | --- |
| `esp32-p4c5-board-front.png` | `~/workspace/esp32-ai-assistant/vendor/osptek-esp32p4c5/images/board-front_en.png` | 294,427 B, PNG 744×571 | P4C5 board front, labelled ports |
| `esp32-p4c5-board-back.png` | `~/workspace/esp32-ai-assistant/vendor/osptek-esp32p4c5/images/board-back_en.png` | 153,612 B, PNG 429×433 | P4C5 board back |
| `xvf3800-pinout.jpg` | `~/workspace/esp32-ai-assistant/docs/images/xvf3800-pinout.jpg` (originally https://files.seeedstudio.com/wiki/respeaker_xvf3800_usb/pinout.jpg) | 388,809 B, JPEG 1464×600 | XVF3800 J3 pinout |
| `xvf3800-gpio-sk.png` | `~/workspace/esp32-ai-assistant/docs/images/xvf3800-gpio_sk.png` (originally https://files.seeedstudio.com/wiki/respeaker_xvf3800_usb/gpio_sk.png) | 79,678 B, PNG 990×525 | XVF3800 GPIO / silkscreen diagram |
| `display-adapter-board-schematic.jpg` | `~/workspace/esp32-ai-assistant/vendor/osptek-display-10.1inch/versions/YDP1010BT006-V1/adapter/adapter-board-schematic.jpg` | 324,883 B, JPEG 1750×931 | BT006 display adapter board schematic (render) |
| `display-adapter-board-photo-bt008.png` | `~/workspace/esp32-ai-assistant/vendor/osptek-display-10.1inch/versions/YDP1010BT008-V1/adapter/未标题-1.png` | 458,836 B, PNG 800×800 | BT008 adapter board photo (the clearest adapter photo in the display submodule; the BT006 folder has no board photo, only the schematic JPG above) |
| `max98357-stereo-pinout.jpg` | Adafruit learn guide, Pinouts–Stereo page image: https://cdn-learn.adafruit.com/assets/assets/000/145/947/medium800/adafruit_products_double.jpg | 151,719 B, JPEG 800×325 | Dual MAX98357A stereo board, front and back: Vin/BCLK/DIN/LRC/GAIN pins, LEFT/RIGHT terminal blocks, gain jumpers. Visually verified 2026-12-06. |
| `sc2336-camera-module-pinout-chapter-3.png` | Rendered from `~/workspace/esp32-ai-assistant/vendor/osptek-esp32p4c5/docs/ESP32-P4-Camera_Spec.pdf`, p. 3 (Ch. 3, 机械结构及 PIN 定义), 200 dpi, rotated upright | 247,437 B, PNG 2339×1654 | SC2336 camera module mechanical drawing + 24-pin table (MIPI lanes, MCLK pin 14, RST 17, SDA/SCL 20/21, AVDD 2.8 V pins 23/24), top/bottom/side views. Visually verified upright and legible 2026-12-06. |

## Gaps / open items

- **XVF3800 datasheet binary PDF** — not in the repo; text extraction only
  (see note above). Re-fetch from the Mouser URL when possible.
- No other gaps: the two image gaps from the inventory draft (MAX98357
  stereo pinout image, SC2336 camera pinout figure) are both resolved above.
