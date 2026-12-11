# esptool — Boot Mode Selection, ESP32-P4 / strapping pins (pointer)

Source: https://docs.espressif.com/projects/esptool/en/latest/esp32p4/advanced-topics/boot-mode-selection.html
Checked: 2026-12-06 (HTTP 200)

This is a pointer file. Read the live esptool page for the authoritative
ESP32-P4 boot-mode / strapping-pin table; it is not bulk-copied here.

## Why this page matters for this project

- ESP32-P4 strapping pins are **GPIO34–GPIO38**. The wiring guide's rule is
  to avoid them for peripherals; in particular **GPIO35 must stay high**
  at boot (GPIO35–GPIO38 select the Chip Boot Mode only — flash LDO voltage
  `VDDO_FLASH` is configured via eFuse `EFUSE_0PXA_TIEH_SEL_0`, per ESP32-P4
  Datasheet §§3.1–3.2 Tables 3-3 & 3-4 — see the live table for the exact
  strapping function of each pin).
- Practical consequences for this build: do not wire the display, camera,
  audio, or I2C lines to GPIO34–38, and do not pull GPIO35 low. The chosen
  I2S1 (GPIO27–30), I2C (GPIO7/8), display-control (GPIO4/5/6/20/21) and
  camera-reset (GPIO26) pins all avoid the ESP32-P4 strapping range. Note,
  however, that on the OSPTEK ESP32-P4C5 Core Board, **P4 GPIO6 is internally
  connected to ESP32-C5 GPIO2** (ESP32-C5 `MTMS`, a JTAG/strapping pin with
  no chip boot-mode effect — C5 boot mode uses `GPIO26–28`; whether C5
  firmware drives `GPIO2` is an open bench check; see Core Board User Guide
  p. 10 / `c5-p4-connection.png`), and
  **P4 GPIO54** is internally connected to `C5CHIP_PU` (plus `R28` `0R` to
  `ESP_RST` on the carrier).
- The same page documents the boot modes (SPI flash boot vs. download mode
  via UART/USB) used when flashing Xiaozhi firmware with `idf.py flash` /
  esptool, and how the BOOT/RESET buttons on the P4C5 board enter download
  mode.
- Related: the XVF3800's own boot selection (QSPI_D1/BOOTSEL, 4.7k pull-up
  for SPI slave boot) is documented in
  `sources/datasheets/xvf3800-datasheet-v3.2.1.md` §6.5 — a separate
  mechanism from the ESP32-P4 strapping pins; do not confuse the two.
