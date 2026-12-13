# AGENTS.md

Guidance for AI coding and research agents working in `esp32-p4c5-ai-assistant-sources`.

## Project Overview

This repository bundles the primary vendor sources (schematics, datasheets, firmware binaries, guides, and reference code) and verified pinout documentation for an **ESP32-P4C5 AI voice assistant** running **xiaozhi-esp32** (`alexmi256/xiaozhi-esp32`, `osptek-p4c5` branch).

Hardware stack:
- **OSPTEK ESP32-P4C5** dev board (`ESP32-P4NRW32X` rev v3.x + `ESP32-C5` Wi-Fi/BT co-processor on the stamp-hole core module)
- **SC2336** 24-pin MIPI-CSI camera (bundled)
- **OSPTEK 10.1" 800×1280 MIPI-DSI touch LCD** (`JD9366TC` in-cell TDDI) + adapter board (bundled)
- **Seeed reSpeaker Flex XVF3800 Linear-4** mic array (core board + 24-pin FPC linear mic array; no XIAO soldered, headers on XIAO pads)
- **Adafruit Dual MAX98357A** stereo I2S Class-D amplifier + **2× 3 W / 8 Ω** speakers
- Regulated **5 V / 3 A** power supply (three separate feeds)

The goal of this repo is to ground every wiring, bring-up, and firmware decision in primary vendor sources rather than guessing.

## First Step in Any New Workspace: Initialize Git Submodules

This repository uses **7 git submodules** under `vendor/` (defined in `.gitmodules`).

**Important:** Whenever you start in a new workspace, a new `git worktree`, or a clone created without `--recurse-submodules`, the `vendor/*` directories exist as **empty directories** (and `git submodule status` will show a leading `-` on uninitialized entries). Before searching schematics, datasheets, examples, or building firmware in `vendor/xiaozhi-esp32`, check and initialize the submodules:

```bash
git submodule status
git submodule update --init --recursive
```

Notes on submodules:
- Four submodules (`vendor/osptek-*`) use HTTPS URLs; three (`vendor/xiaozhi-esp32`, `vendor/respeaker-xvf3800`, `vendor/respeaker-xvf3800-esphome`) use SSH (`git@github.com:...`). Initializing them requires network access and GitHub SSH access (or a local git URL rewrite).
- `vendor/xiaozhi-esp32` points to the project's fork (`alexmi256/xiaozhi-esp32`, forked from `78/xiaozhi-esp32`) tracking the `osptek-p4c5` branch. All firmware changes and PRs for `xiaozhi-esp32` must branch from and merge into **`osptek-p4c5`** on `alexmi256/xiaozhi-esp32` (never `main` or upstream `78/xiaozhi-esp32`). After merging a PR into `osptek-p4c5`, fast-forward `vendor/xiaozhi-esp32` to `origin/osptek-p4c5` and update the submodule pointer in this repo to that merged commit.
- The other six submodules are read-only upstream vendor references — do not modify them or bump their pinned commits unless intentionally updating vendor sources.

## Repository Layout

| Path | Purpose |
|---|---|
| `README.md` | Project overview, component list, settled corrections, key wiring verdicts, clone instructions, and toolchain/board preflight |
| `PINOUTS.md` | Authoritative pin-by-pin tables (`P4C5 J2/J4`, `J6`, `Adapter J3`, `Flex U1` 20-pin header, `Flex XIAO` pads, `Flex` 24-pin FPC, `MAX98357`, speakers/power) and remaining bench-check appendix |
| `PINOUT_REVIEW_SUMMARY.md` | Audit log of 39 verified discrepancies, corrections, and primary citations across all docs — check this before questioning or reverting a documented fix |
| `sources/SOURCES.md` | Master index of direct sources, reference images, rationale for each submodule, and open bench verification items |
| `sources/datasheets/` | Direct datasheets not inside submodules (`esp32-p4-series-datasheet-v0.7.pdf`, `tlv320aic3104-datasheet.pdf`, `tpa3139d2.pdf`, `sy7200a-datasheet.pdf`, `xvf3800-datasheet-v3.2.1.md` [text extraction]) plus `IN-SUBMODULES.md` pointing to PDFs inside `vendor/` |
| `sources/seeed-flex/flex.md` | Sourced summary of the reSpeaker Flex XVF3800 Linear-4 hardware, firmware, and I2S findings |
| `sources/adafruit-max98357/` | Extracted Adafruit MAX98357 learn-guide pages |
| `sources/espressif/` | Pointer notes to live ESP-IDF v6.0.2 I2S and esptool ESP32-P4 boot-mode docs |
| `firmware/` | Merged ESP32-C5 ESP-Hosted slave images and flashing notes (`ESP32-C5_ESP-Hosted_v2.13.1_merged_0x0.bin`) |
| `docs/images/` | Local copies of board photos, schematics, and pinout images (kept outside submodules so GitHub Markdown renders them) |
| `vendor/` | Git submodules: `osptek-esp32p4c5`, `osptek-esp32p4c5-core-board`, `osptek-display-10.1inch`, `osptek-camera-sc2336`, `respeaker-xvf3800`, `respeaker-xvf3800-esphome`, `xiaozhi-esp32` |

## Documentation & Verification Rules

1. **Never guess hardware facts.** Every pin number, signal direction, voltage level, pull-up/down, or I2C address must be traced to a primary source (schematic, datasheet, or vendor code) and cited.
2. **Preserve `VERIFIED` vs `UNVERIFIED` discipline.** Anything not confirmed in a primary source or physically measured on the bench must remain explicitly marked `UNVERIFIED` (or as an unmeasured schematic/budget assumption) per `PINOUTS.md`.
3. **Keep cross-file facts synchronized.** Hardware verdicts are summarized across `README.md`, `PINOUTS.md`, `sources/SOURCES.md`, `sources/seeed-flex/flex.md`, and `sources/espressif/*.md`. When a bench check resolves an open item or corrects a spec, update every affected file so they stay consistent.
4. **Do not duplicate submodule files.** Large PDFs already present in `vendor/` stay in their submodules and are indexed in `sources/datasheets/IN-SUBMODULES.md`. Only copy reference images into `docs/images/` when they need to render in top-level Markdown.
5. **Avoid personal or machine-specific details** in tracked documentation (keep paths generic or clearly scoped).

## Non-Negotiable Hardware Invariants

Do not revert or contradict these settled verdicts without new primary-source or bench evidence:

- **P4C5 power header pins (safety critical):** On both `J2` and `J4`, **`VIN_5V` is pins 1–2 and `GND` is pins 3–4** (never pins 2–3 — that shorts 5 V to GND). Also `J4-6 = +3V3` and `J4-8 = GPIO54` (do not swap).
- **Power distribution:** One regulated 5 V / 3 A supply split into **three separate feeds** (P4C5 USB-C, Flex USB-C, MAX98357 `VIN`) — never power external loads from the P4C5 header 5 V pins.
- **Shared I2S1 bus & AEC fan-out:** Single `I2S1` bus, **32-bit stereo slots**, **XVF3800 as I2S master / ESP32-P4 as I2S slave**: `GPIO27` BCLK (in), `GPIO28` WS/LRCK (in), `GPIO29` RX (from Flex `DATA1`: `ch0` = comms AEC, `ch1` = ASR), `GPIO30` TX (fans out to **both** Flex `DATA0` for AEC far-end reference and MAX98357 `DIN`).
  - Leave Flex 20-pin header `U1` pin 1 (`MCLK`, `X1D11`) **unconnected** on the P4 — the XVF3800 outputs an active `24.576 MHz` clock on it.
  - Flash only I2S firmware (`respeaker_flex_i2s_l16k2ch_v1.0.4.bin`) onto the Flex; **never flash USB firmware** for I2S operation.
  - `l16k2ch_v1.0.4` bus rate is **bench-verified (2026-12-13, Stage 3A `#20`)** at **`16.000 kHz` LRCK / `1.0240 MHz` BCLK** (`64×`, 32-bit stereo, XVF3800 master) via `bench/i2s_clock_probe` — **no 16 ↔ 48 kHz resampling needed** in XiaoZhi.
  - Isolated Dual MAX98357A + 2× 3 W / 8 Ω stereo playback on 32-bit `16.000 kHz` Philips slots (`1.024 MHz` BCLK, `MCLK=UNUSED`) is **bench-verified (2026-12-13, Stage 3B `#21`)** via `bench/max98357_stereo_test` (capped `-18.0 dBFS`, Flex unplugged; **do not reconnect Flex until Stage 3C flashes `I2S_ROLE_SLAVE`**; dedicated 5 V / 3 A PSU feed & full-loudness stereo rail stability remain `UNVERIFIED` / pending).
- **reSpeaker Flex connectors:** Prefer the **20-pin header (`U1`)**. XIAO pads share the same electrical nets — **never wire both to different P4 GPIOs**. XIAO `D2` (`GPIO3`) is active-low XVF3800 hardware reset (do not hold low at boot). The Flex onboard TPA3139D2 only breaks out one speaker JST, so the dual MAX98357A is required for stereo.
- **Shared I2C bus (`GPIO7` SDA / `GPIO8` SCL):** Touch `0x68`, XVF3800 `0x2C`, SC2336 `0x30`. **`0x18` is a dormant address collision** (`ES8311` on P4C5 + `TLV320AIC3104` on Flex) — **no code may address `0x18`** on this bus.
- **ESP-Hosted version pairing:** the P4 host `esp_hosted` and the ESP32-C5 slave firmware must stay on the same **major.minor** line. Current pair: host **2.13.1** (stock `^2.12.11`) ↔ C5 **`ESP-Hosted_v2.13.1`**; do not pair a 2.12.x host with a 2.13.x C5 or vice versa.
- **Display & touch:** Bundle FPC/FFC cables plug into fixed connectors (`SC2336 → P4C5 J1`, `LCD 45P → Adapter J1`, `Adapter J2 → P4C5 J6`); only Adapter **`J3`** is wired by hand. Backlight PWM is on **`GPIO20`** (`25 kHz` LEDC to `SY7200` EN). Touch (`JD9366TC`) must be **polled over I2C** — `TP_INT` is `1.8 V` into a `2.475 V` VIH input, so never configure it as an interrupt. Note `P4 GPIO6` (`TP_RST`) is internally tied to `ESP32-C5 GPIO2`.
- **Reserved & strapping pins:** Avoid ESP32-P4 strapping pins `GPIO34–38` (keep `GPIO35` high at boot). `GPIO14–19` are internal P4↔C5 SDIO (not broken out), `GPIO9–13` are onboard `ES8311` `I2S0` (`GPIO9` = P4→ES8311 `DSDIN`, `GPIO11` = ES8311 `ASDOUT`→P4), and `GPIO54` is `C5CHIP_PU` (C5 reset/enable).

## Toolchain & Flashing Notes

- **ESP-IDF is not vendored** in this repository. Install **ESP-IDF `>= 6.0.1`** with `esp32p4` target support at the system/user level (e.g., `source /opt/esp-idf/export.sh`) before building firmware in `vendor/xiaozhi-esp32`.
- **Board flashing (`J7` rightmost USB-C port, CH343P, typically `/dev/ttyACM0`):** Slide switch `S1` selects **UP = ESP32-P4**, **DOWN = ESP32-C5**. Always verify `S1` before running `esptool` or `idf.py flash`. The ESP32-C5 ESP-Hosted **2.13.1** merged binary (`firmware/ESP32-C5_ESP-Hosted_v2.13.1_merged_0x0.bin`) flashes at `0x0` (see `README.md` § Toolchain & Board Preflight).

## Git & Pull Request Conventions

- **This repo (`esp32-p4c5-ai-assistant-sources`):** Branch from up-to-date `main` using descriptive names (e.g., `docs/...`, `chore/...`, `fix/...`) and target `main` in PRs.
- **Firmware fork (`vendor/xiaozhi-esp32` → `alexmi256/xiaozhi-esp32`):** Branch from up-to-date `osptek-p4c5`, push feature branches to `alexmi256/xiaozhi-esp32`, and open/merge PRs into **`osptek-p4c5`** (not `main` or upstream `78/xiaozhi-esp32`). Once merged, update this repo's `vendor/xiaozhi-esp32` submodule pointer to the final merged commit on `origin/osptek-p4c5`.
- **End-to-end delivery workflow (do not stop with uncommitted changes):** When completing an issue that modifies `vendor/xiaozhi-esp32`, finish the full two-PR sequence before considering the task done:
  1. Never leave verified firmware changes uncommitted or on a detached `HEAD` in `vendor/xiaozhi-esp32`. Create a feature branch from up-to-date `origin/osptek-p4c5`, commit the verified changes, push the branch to `alexmi256/xiaozhi-esp32`, and open a PR targeting `osptek-p4c5`.
  2. Wait for the `xiaozhi-esp32` PR to be merged into `osptek-p4c5` (do not pin an unmerged feature-branch commit in this repo).
  3. After merge, fetch and check out the merged `origin/osptek-p4c5` commit in `vendor/xiaozhi-esp32`, commit the updated submodule pointer (along with any doc/verification updates) on a branch from up-to-date `origin/main` in `esp32-p4c5-ai-assistant-sources`, push, and open a PR targeting `main`.
- Use concise Conventional Commit prefixes (`docs:`, `chore:`, `fix:`, `feat:`) for commit messages and PR titles.
- Reference staged GitHub issues (`Refs #<n>` / `Closes #<n>`) in PR descriptions when applicable.
- Review `git status` and `git diff` before committing to ensure no unintended submodule pointer changes or temporary build artifacts are included.
