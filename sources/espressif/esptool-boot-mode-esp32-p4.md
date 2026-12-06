# esptool — Boot Mode Selection, ESP32-P4 / strapping pins (pointer)

Source: https://docs.espressif.com/projects/esptool/en/latest/esp32p4/advanced-topics/boot-mode-selection.html
Checked: 2026-12-06 (HTTP 200)

This is a pointer file. Read the live esptool page for the authoritative
ESP32-P4 boot-mode / strapping-pin table; it is not bulk-copied here.

## Why this page matters for this project

- ESP32-P4 strapping pins are **GPIO34–GPIO38**. The wiring guide's rule is
  to avoid them for peripherals; in particular **GPIO35 must stay high**
  at boot (it selects the boot mode / flash voltage behaviour — see the live
  table for the exact strapping function of each pin).
- Practical consequences for this build: do not wire the display, camera,
  audio, or I2C lines to GPIO34–38, and do not pull GPIO35 low. The chosen
  I2S1 (GPIO27–30), I2C (GPIO7/8), display-control (GPIO4/5/6/20/21) and
  camera-reset (GPIO26) pins all avoid the strapping range.
- The same page documents the boot modes (SPI flash boot vs. download mode
  via UART/USB) used when flashing Xiaozhi firmware with `idf.py flash` /
  esptool, and how the BOOT/RESET buttons on the P4C5 board enter download
  mode.
- Related: the XVF3800's own boot selection (QSPI_D1/BOOTSEL, 4.7k pull-up
  for SPI slave boot) is documented in
  `sources/datasheets/xvf3800-datasheet-v3.2.1.md` §6.5 — a separate
  mechanism from the ESP32-P4 strapping pins; do not confuse the two.
