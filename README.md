# ESP32-P4C5 AI Assistant — Vendor Sources

## The problem

An AI voice assistant on an OSPTEK ESP32-P4C5 board, first running [xiaozhi-esp32](https://github.com/alexmi256/xiaozhi-esp32/tree/osptek-p4c5) (`osptek-p4c5` branch, forked from [78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32)), with a bundled SC2336 camera and a 10.1-inch MIPI-DSI touch LCD, a reSpeaker Flex XVF3800 Linear-4 mic array, a dual Adafruit MAX98357A stereo I2S amplifier, and two 3 W / 8 Ω speakers.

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

One shared I2S1 bus, 32-bit stereo slots, with the **XVF3800 as master and the P4 as slave** (see [PINOUTS.md](PINOUTS.md) §4.5 — `reSpeaker_Flex` Issues #1 and #2 confirm that all Flex I2S firmwares run with the XVF3800 as I2S master and output a **24.576 MHz** MCLK on header pin 1, despite the firmware repo calling them "slave" images and Seeed's test sketch setting `cfg.is_master = true`; configure the P4 as I2S slave first and scope BCLK/LRCK):

- BCLK GPIO27 and WS (LRCK) GPIO28 are **inputs** from the XVF3800; TX GPIO30 and RX GPIO29 are the P4's data lines.
- TX (GPIO30) fans out to **both** XVF3800 DATA0 (its AEC far-end reference) **and** MAX98357 DIN (stereo speakers).
- Without that reference, the XVF3800's AEC / barge-in degrades — the mic array cannot tell played-back audio from a voice. The fan-out is not a shortcut; it is what makes AEC work.
- Mic: XVF3800 DATA1 → P4 GPIO29 (stereo processed out: ch0 = comms AEC, ch1 = ASR).
- Bus sample rate **bench-verified (2026-12-13, Stage 3A `#20`)** for `respeaker_flex_i2s_l16k2ch_v1.0.4.bin`: passive ESP32-P4 `PCNT` probe (`bench/i2s_clock_probe`) measured **`16.000 kHz` LRCK / `1.0240 MHz` BCLK** (`BCLK/LRCK = 64.00`, 32-bit stereo slots, XVF3800 = I2S master), matching `reSpeaker_Flex` Issue #2 and Seeed's `udp_streaming`/`record_playback` sketches. **No 16 ↔ 48 kHz resampling is needed for XiaoZhi.** (MakerGuides and `xiaozhi-esp32` observed `48 kHz` / `3.072 MHz` BCLK only on preinstalled Circular units; MakerGuides' `1:2` interpolation was for 24 kHz OpenAI audio → 48 kHz.)

### 2. The XIAO pads ARE a connection point

An earlier claim that the XIAO pads "aren't a connection point" was wrong. The XVF3800 is designed to host an XIAO ESP32-S3 soldered there; headers are soldered where an XIAO would go, so the pads are fully accessible and electrically the same nets as the **20-pin header (`U1`)**.

- **The 20-pin header (`U1`) is preferred** for P4 wiring: standard 2.54 mm header, all signals including +5 V / SPI / VDDIO / GND in one connector, mechanically robust.
- The XIAO pads are usable and equivalent for the I2S/I2C nets (D6–D9 = DATA1/DATA0/LRCK/BCLK, D4/D5 = I2C SDA/SCL, D10 = MCLK).
- **NEVER wire both connectors to different P4 GPIOs** — same net means shorted GPIOs.
- **D2 IS the XVF3800 hardware reset on this board** (XIAO GPIO3, active low). An earlier note said D2 was a spare GPIO and no reset existed — that was wrong for the Flex. A host GPIO may drive D2 low to reset the XVF3800, but never hold it low at boot: GPIO3 is an ESP32-S3 strapping pin (JTAG source select). The Flex also has a physical RST button and a Boot button (hold at power-on = Safe Mode).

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
| [respeaker/reSpeaker_Flex](https://github.com/respeaker/reSpeaker_Flex) | `99a5047129c158beb655daf5f38b325ebef0974a` | `vendor/respeaker-xvf3800` | Flex firmware repo (`xmos_firmwares/i2s/v1.0.4/respeaker_flex_i2s_l16k2ch_v1.0.4.bin` for this build — I2S, linear geometry, 16 kHz pipeline, 2 channels). **Do not flash any USB firmware onto the Flex** — it disables the I2S path. |
| [alexmi256/xiaozhi-esp32](https://github.com/alexmi256/xiaozhi-esp32/tree/osptek-p4c5) (`osptek-p4c5`, fork of [78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32)) | `3037463eb339151db2c73e17750867e3b1f42dd7` | `vendor/xiaozhi-esp32` | Xiaozhi firmware fork (`osptek-p4c5` dev branch); OSPTEK ESP32-P4C5 board (`osptek-p4c5-onboard-audio` / `osptek-p4c5-respeaker-audio`) with Stage 1.2 headless bring-up, C5 ESP-Hosted 2.13.1 alignment, Stage 1.3 10.1" JD9366TC MIPI-DSI display (1280×800 landscape) + polled touch, Stage 1.4 SC2336 MIPI-CSI camera (`esp_video`, open-drain `GPIO26`), and Stage 2.1 `Adapter J3-1` → `GPIO20` `25 kHz` `PwmBacklight` + `PowerSaveTimer` idle dimming/sleep-wake; custom-board guide (`docs/custom-board.md`); closest P4 boards (Waveshare P4 WiFi6 touch LCD, P4 Function EV board, Seeed XIAO ESP32-S3 + XVF3800) |
| [osptek/esp32-p4c5-core-board](https://github.com/osptek/esp32-p4c5-core-board) | `72eec71bc2dfc9ac94ae81fda6e32a6a10c31cca` | `vendor/osptek-esp32p4c5-core-board` | Core-module details (`GPIO14–19` SDIO, `GPIO6 ↔ C5 GPIO2`, `GPIO54 = C5CHIP_PU`) |
| [formatBCE/Respeaker-ESPHome-integration](https://github.com/formatBCE/Respeaker-ESPHome-integration) | `5b4e8a6bd95ce9c17ca13182e6b2a1bdb7766acd` | `vendor/respeaker-xvf3800-esphome` | ESPHome XVF3800 config (unified repo: Lite + XVF3800 + Koala); verified the 0x18 collision (AIC3104 on the host I2C bus via XIAO GPIO5/6 = 20-pin header `U1` pins 5–6). Includes v1.1.0 master-48k firmware and `decimator` component (48→16 kHz, keeps 1 frame of 3, no filter). |

Deliberately **not** added as submodules: the Waveshare ESP32-P4 platform (referenced for its `16_video_lcd_display` example) and the xiaozhi forks [hairift/Riri-Boneka-v1.1-main](https://github.com/hairift/riri-boneka-v1.1-main) and [Liwuyuee/xiaozhi-esp32-local](https://github.com/liwuyuee/xiaozhi-esp32-local) — each is a single-README reference in the research repo, not a source this build depends on.

> **Firmware fork workflow (`vendor/xiaozhi-esp32`):** This project uses the [alexmi256/xiaozhi-esp32](https://github.com/alexmi256/xiaozhi-esp32/tree/osptek-p4c5) fork of `78/xiaozhi-esp32`. All firmware changes and PRs for `xiaozhi-esp32` should branch from and be merged into the **`osptek-p4c5`** branch in `alexmi256/xiaozhi-esp32` (not `main` or upstream). After a PR merges into `osptek-p4c5`, update this repo's `vendor/xiaozhi-esp32` submodule pointer to the resulting merged commit on `origin/osptek-p4c5`.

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

The board actually used in this build. See [`sources/seeed-flex/flex.md`](sources/seeed-flex/flex.md) for the sourced summary: split core + linear array on a 24-pin FPC, TPA3139D2 amp, 20-pin host header (`U1`), XIAO D2 = reset, I2S firmware `respeaker_flex_i2s_l16k2ch_v1.0.4.bin` in [respeaker/reSpeaker_Flex](https://github.com/respeaker/reSpeaker_Flex), Safe Mode via the Boot button, and the I2S clock/rate findings (`reSpeaker_Flex` Issues #1 and #2 confirm XVF3800 is I2S master and MCLK is a `24.576 MHz` output; bench-verified on this unit 2026-12-13 via `bench/i2s_clock_probe`: `l16k2ch_v1.0.4` clocks **`16.000 kHz` LRCK / `1.0240 MHz` BCLK**, 32-bit stereo — see [PINOUTS.md](PINOUTS.md) §4.5).

### Direct sources — datasheets (`sources/datasheets/`)

| File | Useful for |
|---|---|
| `esp32-p4-series-datasheet-v0.7.pdf` | ESP32-P4 series datasheet, pre-release v0.7: pin functions, strapping, electrical specs |
| `tlv320aic3104-datasheet.pdf` | TLV320AIC3104 Rev. G: the XVF3800 board's audio codec — the chip at I2C 0x18 behind the dormant address collision |
| `tpa3139d2.pdf` | TPA3139D2 (TI SLOS810A, 41 pp, 3,189,892 B, %PDF verified): the Flex board's amp — 10-W stereo Class-D, 3.5–14.4 V. Only one speaker is brought out on the Flex (2-pin JST), so it drives one speaker in practice; whether it is wired PBTL or single-channel BTL is UNVERIFIED (no Flex schematic published). |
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
| `header_pinout.jpg` | Flex core board: 20-pin host header with XMOS GPIO labels, XIAO pads with I2S/I2C labels, SPEAKER JST, 12 V terminal (Seeed Flex wiki) |
| `pinheader_1.png` | Flex 20-pin header schematic snippet: MCLK/LRCK/DATA0/DATA1/DATA2, I2C SDA/SCL with 4.7 kΩ pull-ups to VDDIO, SPI, 5 V in (Seeed Flex wiki) |
| `pinheader_2.jpg` | Flex core board overview with the 20-pin header highlighted (Seeed Flex wiki) |
| `display-adapter-board-schematic.jpg` | BT006 display adapter board schematic (render) |
| `display-adapter-board-photo-bt008.png` | BT008 adapter board photo (the clearest adapter photo in the display submodule) |
| `max98357-stereo-pinout.jpg` | Dual MAX98357A stereo board, front and back |
| `sc2336-camera-module-pinout-chapter-3.png` | SC2336 camera module mechanical drawing + 24-pin table, rendered from the camera spec PDF Ch. 3 |

### Not duplicated here

Files already inside the submodules are **not** duplicated under `sources/` — see [`sources/datasheets/IN-SUBMODULES.md`](sources/datasheets/IN-SUBMODULES.md) for the pointer list (P4C5 schematic V1.5, SC2336 datasheet, JD9366TC datasheet, adapter schematics, XVF3800 firmware). Full detail on every direct source is in [`sources/SOURCES.md`](sources/SOURCES.md).

## Clone

```bash
git clone --recurse-submodules git@github.com:alexmi256/esp32-p4c5-ai-assistant-sources.git
cd esp32-p4c5-ai-assistant-sources
git submodule update --init --recursive
```

> **New workspaces & `git worktree`s:** When opening a fresh worktree or a clone created without `--recurse-submodules`, `vendor/*` directories start empty. Run `git submodule update --init --recursive` before inspecting vendor schematics/datasheets or building `vendor/xiaozhi-esp32`.

## Toolchain & Board Preflight

ESP-IDF is **not** vendored in this repository; install it at the system/user level and activate it in your shell before building firmware in `vendor/xiaozhi-esp32`:

1. **Install ESP-IDF `>= 6.0.1`** with `esp32p4` target support (required by `vendor/xiaozhi-esp32/main/idf_component.yml`; verified with `ESP-IDF v6.1.1` via `/opt/esp-idf/export.sh`).
   - On Linux, ensure your user has serial port permissions (`uucp` group on Arch, `dialout` on Debian/Ubuntu) for the J7 debug USB-C port (CH343P USB-UART, typically `/dev/ttyACM0`).
   - Verify the toolchain: `idf.py --version`.
2. **Flash the ESP32-C5 wireless co-processor**:
   - Set slide switch `S1` **DOWN** (ESP32-C5) and connect USB-C to **J7** (rightmost port).
   - Flash the merged ESP-Hosted **2.13.1** binary at `0x0` (not `0x10000`):
     ```bash
     esptool --chip esp32c5 -p /dev/ttyACM0 -b 460800 write-flash 0x0 \
       firmware/ESP32-C5_ESP-Hosted_v2.13.1_merged_0x0.bin
     ```
   - The C5 must stay on the same `esp_hosted` major.minor line as the P4 host (2.13.x here). The old vendor `ESP32-C5_ESP-Hosted_v2.12.9` image remains in `vendor/osptek-esp32p4c5/firmware/` for reference only.
3. **Switch back to ESP32-P4** (`S1` **UP**) and verify detection:
   ```bash
   esptool --chip esp32p4 -p /dev/ttyACM0 chip-id
   ```
   - **Verified hardware capture (2026-12-12, `/dev/ttyACM0`):** `ESP32-P4` rev `v3.2`, 32 MB PSRAM @ 200 MHz, **16 MB Boya external SPI flash** (`spi_flash: detected chip: boya` with `CONFIG_SPI_FLASH_SUPPORT_BOYA_CHIP=y`, zero generic-driver warnings), and C5 **ESP-Hosted 2.13.1** co-processor (`Identified slave [esp32c5]`, `TRANSPORT_TX_ACTIVE`, `got co-processor transport size: 1536`, `transport size matches host transport size: 1536`). The P4 host resolves `esp_hosted 2.13.1` from the stock `^2.12.11`; the temporary OSPTEK `~2.12.9` pin was removed in `alexmi256/xiaozhi-esp32#4`.
4. **Stage 1.2 headless build & flash notes (`vendor/xiaozhi-esp32`):**
   - **Use `scripts/build.py` (not bare `idf.py build`):** `python3 scripts/build.py osptek/esp32-p4c5-ai-assistant --name osptek-p4c5-onboard-audio` is required to enable WakeNet/AFE (`srmodels.bin` packed into `generated_assets.bin`) for headless voice bring-up.
   - **Use `idf.py -p /dev/ttyACM0 flash` (not `merged-binary.bin` at `0x0`):** `idf.py flash` preserves the `nvs` partition (stored Wi-Fi credentials and activation state), whereas flashing `merged-binary.bin` at `0x0` wipes `nvs`.
   - **Stage 1.2 follow-up bench verification (2026-12-12, `alexmi256/xiaozhi-esp32#4`, merged at `815114b` on `osptek-p4c5`):** Flashed `osptek-p4c5-onboard-audio` (`NoDisplay`) on `/dev/ttyACM0` (`S1=UP`) with C5 **ESP-Hosted 2.13.1** and verified a mismatch-free `esp_hosted 2.13.1` ↔ C5 `2.13.1` SDIO handshake with transport-size negotiation (`1536`), `ES8311` (`0x18`, `I2S0`) + `NS4150` (`GPIO53`) init, Wi-Fi association and DHCP lease, activation, and WakeNet `wn9_hiesp` load. The earlier Stage 1.2 run (`#3`, C5 `2.12.9` + host `2.12.13`) verified SoftAP provisioning, Wi-Fi persistence, `BOOT`/wake-word trigger, and multi-turn voice; the 2.13.1 build preserves the same headless path.
   - **Stage 1.3 display & polled touch bench verification (2026-12-12, `alexmi256/xiaozhi-esp32#5`, merged at `a192393` on `osptek-p4c5`):** Flashed `osptek-p4c5-onboard-audio` (`OsptekLcdDisplay` + `NoBacklight`, `J3` disconnected) on `/dev/ttyACM0` (`S1=UP`) with `CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL=0` and `CONFIG_ESP_HOSTED_MEMPOOL_PREFER_SPIRAM=y` (keeping `181–206 KB` free internal SRAM alongside `esp_hosted`). Verified `JD9366TC` MIPI-DSI (`0x0A=0x9C`, `LV_DISPLAY_ROTATION_90` → `1280×800` landscape), polled I2C touch (`0x68`, chip ID `0x9032`) tracking across the full screen, and concurrent Wi-Fi + voice conversation with `ES8311`/`J9` audio.
   - **Stage 1.4 SC2336 camera bench verification (2026-12-13, `alexmi256/xiaozhi-esp32#6`, merged at `55f5024` on `osptek-p4c5`):** Flashed `osptek-p4c5-onboard-audio` on `/dev/ttyACM0` (`S1=UP`, NVS-preserving `idf.py flash`, `J3` disconnected). Verified `SC2336` detection (`0x30`, `PID=0xcb3a`) on shared `I2C_NUM_1` (`GPIO7`/`GPIO8`, `100 kHz`) with explicit open-drain `CSI_RST` (`GPIO26`), `EspVideo` initialization (`150 frames in 5007ms`, `1280×720` `RAW8` → ISP `UYVY`, `self.camera.take_photo` registered), `JD9366TC` DSI + polled touch (`0x68`/`0x9032`), `ES8311`/`NS4150` audio, `esp_hosted 2.13.1` Wi-Fi + MQTT, `wn9_hiesp` WakeNet (`~174 KB` free internal SRAM), and end-to-end live camera preview + XiaoZhi vision Q&A with touch and Wi-Fi remaining connected.
   - **Stage 2.1 backlight PWM & idle dimming bench verification (2026-12-13, `alexmi256/xiaozhi-esp32#7`, merged at `3037463` on `osptek-p4c5`):** Flashed `osptek-p4c5-onboard-audio` on `/dev/ttyACM0` (`S1=UP`, NVS-preserving `idf.py flash`) with `Adapter J3-1` (`LCD_BL`) → `P4C5 J4-31` (`GPIO20`) wired (`J3-2`/`GPIO21`, `J3-4`/`GPIO4`, `J3-3`/`GPIO5`, `J3-5`/`GPIO6`, and adapter `J4` unconnected). Verified on boot & bench: `PwmBacklight` (`GPIO_NUM_20`, non-inverted, `25 kHz` LEDC), `self.screen.set_brightness` registered, `0%` completely off, `10%`/`25%`/`50%`/`75%`/`100%` dimming steps, NVS brightness persistence & `0%` boot recovery (`10%` fallback), and `60 s` idle dimming (`10%`). Still **not yet bench-confirmed / `UNVERIFIED`**: `300 s` (5-minute) idle screen-off (`0%`) & post-`0%`-sleep wake cycle.
   - **Stage 2.2 SY7200A marking, dimming quality & warm-reboot touch recovery (`#19`, 2026-12-13):** Inspected physical LCD adapter boost IC `U1` marking (`HYHNB` → **Silergy `SY7200AABC` / `SY7200A`** per `sources/datasheets/sy7200a-datasheet.pdf` pp. 1–2, top mark `HYxyz`), confirmed **no visible flicker and no audible coil whine** at `25 kHz` across `10%–100%`, and ran 4 consecutive warm P4 resets on `/dev/ttyACM0` (3× DTR/RTS + 1× software `esp_restart()` via serial CLI `reboot`, no power cycle) with `J3-5` (`TP_RST`) unwired — `JD9366TC` display (`0x0A=0x9C`) and polled touch (`0x68`, chip ID `0x9032`) recovered cleanly with normal touch response every time. **Decision:** leave `J3-5` (`TP_RST` → `P4 GPIO6`) **unwired** (avoiding any `ESP32-C5 GPIO2` contention); Stage 2 exit gate met.
   - **Stage 3A Flex DFU flash & passive `PCNT` I2S clock probe (`#20`, 2026-12-13):** Connected the 24-pin FPC linear mic array, flashed `respeaker_flex_i2s_l16k2ch_v1.0.4.bin` via `dfu-util` over XMOS USB-C, and verified `BOOT`-button Safe Mode recovery (`2886:801c`). Flashed standalone passive ESP32-P4 `PCNT` clock probe (`bench/i2s_clock_probe`, `GPIO27`/`GPIO28` strictly `GPIO_MODE_INPUT` with pull-downs, NVS-preserving `idf.py flash`) on `/dev/ttyACM0` (`S1=UP`) and wired `U1-20` (`BCLK`) → `J2-32` (`GPIO27`), `U1-2` (`LRCK`) → `J2-29` (`GPIO28`), `U1-4` → `J2-3/4` (`GND`) with `U1-1` (`MCLK`) left unconnected. Measured **`16.000 kHz` LRCK** (`1600` edges / `100.0 ms`) and **`1.0240 MHz` BCLK** (`102394` edges / `100.0 ms`, `BCLK/LRCK = 64.00`, **32-bit stereo slots**, **XVF3800 = I2S master**, **no resampling needed for XiaoZhi**), confirming physical `U1` DIP orientation (`PINOUTS.md` Appendix `#1`, `#2`). Multimeter-dependent checks (`PINOUTS.md` Appendix `#6` `XIAO_D2` continuity, `#7` `VDDIO` voltage, `#8` bench current / unloaded `5.0 V` supply verification) and direct `U1-1 MCLK` scope probing remain `UNVERIFIED` (no multimeter/oscilloscope on hand).
   - **Stage 3B isolated Dual MAX98357A + stereo speakers playback test (`#21`, 2026-12-13):** With the reSpeaker Flex completely disconnected (and LCD/camera temporarily detached for wiring convenience), built and flashed standalone `bench/max98357_stereo_test` (`I2S_NUM_1` temporary `I2S_ROLE_MASTER`, `16,000 Hz`, 32-bit stereo Philips, `1.024 MHz` BCLK, `MCLK=UNUSED`, `BCLK=GPIO27`/`J2-32`, `LRC=GPIO28`/`J2-29`, `DIN=GPIO30`/`J2-27`, capped `-18.0 dBFS`, NVS-preserving `idf.py flash`) on `/dev/ttyACM0` (`S1=UP`). Verified alternating Left (`440 Hz`), Right (`660 Hz`), and simultaneous stereo (`440 Hz` + `660 Hz`) playback across both 3 W / 8 Ω speakers (`GAIN` open = 9 dB, `"Close for 3V"` jumper open) with zero brownouts or resets on `/dev/ttyACM0`. **Deferred / `UNVERIFIED`:** this bench run powered `VIN` temporarily from `J2-1` on Thunderbolt USB-C at capped `-18.0 dBFS` with LCD/camera disconnected; assembling the dedicated **5 V / 3 A 3-feed PSU harness + star ground** and verifying full-loudness stereo rail stability remain `UNVERIFIED` (move `VIN` off `J2-1` onto the dedicated 5 V PSU feed before full-load Stage 3C/3D, and do **not** reconnect the Flex until Stage 3C flashes `I2S_ROLE_SLAVE` firmware).

## Pointers

- **[AGENTS.md](AGENTS.md)** — guidance for AI coding and research agents (new-workspace submodule initialization, repo layout, verification rules, hardware invariants, and PR workflow).
- **[PINOUTS.md](PINOUTS.md)** — pin-by-pin tables (§1 P4C5 headers, §2 SC2336 single-connection note, §3 LCD + adapter, §4 reSpeaker Flex 20-pin header, XIAO pads, and 24-pin FPC mic interface, §5 MAX98357, §6 speakers + power) and reference images.
- **[PINOUT_REVIEW_SUMMARY.md](PINOUT_REVIEW_SUMMARY.md)** — independent pinout review summary documenting every verified discrepancy, correction, and authoritative vendor source citation across all user-written docs.
- **[sources/SOURCES.md](sources/SOURCES.md)** — index of every direct source in this repo, with sizes and what each file is useful for.
- **[bench/i2s_clock_probe/](bench/i2s_clock_probe/)** — standalone passive ESP32-P4 `PCNT` I2S clock probe firmware used in Stage 3A (`#20`) to verify `BCLK` (`GPIO27`) and `LRCK` (`GPIO28`) frequencies without an oscilloscope.
- **[bench/max98357_stereo_test/](bench/max98357_stereo_test/)** — standalone isolated Dual MAX98357A stereo playback test firmware used in Stage 3B (`#21`, temporary `I2S_ROLE_MASTER` at `16 kHz` / 32-bit stereo — keep Flex unplugged).
- **[firmware/](firmware/)** — merged ESP32-C5 ESP-Hosted images, checksums, and flashing provenance.
- **Research repo (local-only, NOT included here):** `~/workspace/esp32-ai-assistant` — wiring guide, draft Xiaozhi board port, and the pinout audits. Path only; it is not part of this repo.

## Key wiring verdicts (brief)

- I2S1 shared bus, **XVF3800 master, P4 slave, 32-bit stereo**: BCLK GPIO27 (in), WS GPIO28 (in), TX GPIO30 (out), RX GPIO29 (in). **Bench-verified (2026-12-13, Stage 3A `#20`)** via passive P4 `PCNT` probe (`bench/i2s_clock_probe`): `respeaker_flex_i2s_l16k2ch_v1.0.4.bin` runs with **XVF3800 as I2S master** at **`16.000 kHz` LRCK / `1.0240 MHz` BCLK** (`64×`, 32-bit stereo) — **no resampling needed for XiaoZhi**.
- TX GPIO30 fans out to XVF3800 DATA0 (AEC reference) and MAX98357 DIN; mic XVF3800 DATA1 → GPIO29 (`ch0` = comms AEC, `ch1` = ASR).
- MCLK (Flex 20-pin header `U1` pin 1, `X1D11`): **active 24.576 MHz output from the XVF3800** (measured in `reSpeaker_Flex` Issue #2) — do not drive it from the P4; leave unconnected.
- XVF3800 reset exists on this board: XIAO D2 pad (GPIO3, active low, never held low at boot) or the RST button. Safe Mode: hold the **Boot** button while powering on (there is no Mute button on the Flex).
- Shared I2C GPIO7 SDA / GPIO8 SCL: touch 0x68, XVF3800 0x2C, camera 0x30; 0x18 is a dormant ES8311 + AIC3104 collision — never address 0x18.
- Flex onboard amp (TPA3139D2) drives **one** speaker only via its JST connector, so the dual MAX98357 is still needed for two-speaker stereo. The 3.5 mm jack mutes the JST speaker when both are connected.
- Backlight: GPIO20 designated (25 kHz LEDC PWM via SY7200 EN); GPIO23 is an alternative only if the firmware pin changes too.
- Touch: JD9366TC in-cell, I2C 0x68, polled — TP_INT is 1.8 V into a 2.475 V VIH input, never use as an interrupt.
- Power: one regulated 5 V / 3 A supply, three separate feeds (P4C5 USB-C, Flex USB-C, MAX98357 VIN direct) — never via the P4C5 header 5 V pins. The Flex also has a 12 V terminal (P1 priority) for full 10 W speaker output, usable alongside USB-C for data.
- VIN_5V is J2/J4 pins 1–2; GND is pins 3–4. (An earlier guide said pins 2–3 — that shorts 5 V to GND. Do not use any copy that says pins 2–3.)
