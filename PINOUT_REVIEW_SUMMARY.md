# Pinout Documentation Review Summary

## 1. Executive Summary

This document summarizes the complete pin-by-pin and specification-by-specification review of all user-written pinout documentation in this repository on branch `docs/pinout-review-corrections`.

- **Scope:** Every user-written documentation file (`PINOUTS.md`, `README.md`, `sources/SOURCES.md`, `sources/seeed-flex/flex.md`, `sources/espressif/esp-idf-v6.0.2-i2s-esp32-p4.md`, `sources/espressif/esptool-boot-mode-esp32-p4.md`, `sources/datasheets/IN-SUBMODULES.md`, plus headers on `sources/adafruit-max98357/*.md` and `sources/datasheets/xvf3800-datasheet-v3.2.1.md`) was verified against the vendored schematics, datasheets, board photos, firmware sources, and authoritative online vendor documentation.
- **Components covered:**
  1. OSPTEK ESP32-P4C5 dev board & Core Board (`ESP32-P4NRW32X` rev v3.x + `ESP32-C5HF4`) and Espressif P4/C5 references
  2. Bundled SC2336 24-pin MIPI-CSI camera module
  3. Bundled OSPTEK 10.1" 800×1280 MIPI-DSI in-cell LCD (`JD9366TC`) and adapter board (`V1.1`)
  4. Seeed reSpeaker Flex XVF3800 Linear-4 (core board + 24-pin FPC linear mic array)
  5. Adafruit Dual MAX98357A Stereo I2S Class-D amplifier
  6. Bundled 2× 3 W / 8 Ω speakers and 5 V / 3 A power budget
- **Scope boundary:** Only existing user-written documentation was reviewed and corrected; no new wiring guides or interconnect tables were added.
- **Summary of findings:** **39 deduplicated discrepancies** were identified and corrected across the repository (4 Critical / 4 High, 16 Major/Medium, and 15 Minor/Low/Info), including two hardware-damaging or non-functional pinout errors (`J4-6`/`J4-8` power-vs-GPIO swap and `GPIO9`/`GPIO11` ES8311 I2S0 direction swap), false attribution of HS USB 2.0 OTG to `GPIO24/25`, an undocumented internal `P4 GPIO6 ↔ C5 GPIO2` connection on `TP_RST`, reversed `P4C5 J6` MIPI-DSI signal directions, false `UNVERIFIED` claims for `ESP32-P4NRW32X`, `GPIO14–19` SDIO, `GPIO32/33` I3C, and `SC2336 DVDD`, a cross-file I2S master/slave, MCLK (`24.576 MHz`), and sample-rate contradiction, `1:2` vs `1:3` resampling math, wrong DFU PID (`001a` vs `801c`), and stale header/figure/cross-reference metadata.

---

## 2. Discrepancy Index (All Components)

| ID | Severity | Area | File(s) & Section | Summary of Discrepancy |
|---|---|---|---|---|
| **P4-01** | Critical | P4C5 J4 | `PINOUTS.md` §1.3 J4-6/8, §1.4; `SOURCES.md` | `J4-6` (`+3V3`) and `J4-8` (`GPIO54`) were swapped |
| **P4-02** | Critical | P4C5 J4 / ES8311 | `PINOUTS.md` §1.3 J4-25/26/28, §1.4 | `GPIO9` (`DSDIN`) and `GPIO11` (`ASDOUT`) I2S0 directions swapped |
| **P4-03** | Critical | P4C5 USB OTG | `PINOUTS.md` §1.2 J2-33/34, §1.4, §1.7 | HS USB 2.0 OTG attributed to `GPIO24/25` instead of Core Board `DM/DP` (pins 48/49) |
| **P4-04** | Critical | I2S Master / MCLK / Rate | `esp-idf-v6.0.2-i2s-esp32-p4.md`, `PINOUTS.md`, `README.md`, `flex.md`, `SOURCES.md` | Cross-file contradiction on I2S master/slave, `24.576 MHz` MCLK output, and `16 kHz` vs `48 kHz` rate |
| **P4-05** | Major | P4↔C5 Internal IO | `PINOUTS.md` §1.3 J4-23, §1.4, §3.3 J3-5; `esptool-boot-mode-esp32-p4.md`; `SOURCES.md` | Undocumented internal `P4 GPIO6 ↔ ESP32-C5 GPIO2` (`MTMS`) link on `TP_RST` (C5 firmware usage pending bench check) |
| **P4-06** | Major | `GPIO54` / `R28` / `K1` | `PINOUTS.md` §1.3 J4-8, §1.4, §1.7; `SOURCES.md` | `GPIO54` = `C5CHIP_PU` tied via `R28` (`0R`) to `U10` `4B1` (`ESP_RST` reset mux), not `BOOT`; `K1` drives `ESP_RST` per `S1` |
| **P4-07** | Major | P4C5 Orientation | `PINOUTS.md` Fig. 1, §1.2, §1.3 | `J4` is the LEFT header and `J2` is the RIGHT header in Figure 1 (not "upper"/"lower") |
| **P4-08** | Major | `GPIO35` Strapping | `esptool-boot-mode-esp32-p4.md` | False claim that `GPIO35` selects flash voltage (`VDDO_FLASH` is eFuse `EFUSE_0PXA_TIEH_SEL_0`) |
| **P4-09** | Major | SoC Part Number | `PINOUTS.md` §1, Appendix #10; `SOURCES.md` | `ESP32-P4NRW32X` (rev v3.x) marked `UNVERIFIED` despite being legible on Core/Module User Guide photos |
| **P4-10** | Major | `GPIO14–19` SDIO | `PINOUTS.md` §1.4; `SOURCES.md` | `GPIO14–19` P4↔C5 SDIO mapping marked `UNVERIFIED` despite being documented in Core User Guide p. 10 |
| **P4-11** | Minor | `GPIO36` Role | `PINOUTS.md` §1.2 J2-21, §1.4 | Described as `"Debug / auto-download"` instead of Download Boot strap (`R24 10 kΩ` PU only) |
| **P4-12** | Minor | `C5_IO28/27/26/25` | `PINOUTS.md` §1.3 J4-9..12 | Omitted `R55` (`0R`), misstated `R56` (unpopulated C6-only on V1.5), marked 3.3 V UNVERIFIED, omitted C5 strap status |
| **P4-13** | Minor | `GPIO0` / Free GPIOs / `LP_GPIO` | `PINOUTS.md` §1.3 J4-7, J4-18..20, §1.4 | False `GPIO0` boot-behaviour note; `34, 35` listed as free GPIOs; `GPIO1/3` omitted as `LP_GPIO`s |
| **P4-14** | Minor | `GPIO32/33` I3C | `PINOUTS.md` §1.2 J2-25/26 | P4 I3C peripheral marked `UNVERIFIED` despite Table 2-8 (`I3C_MST_SCL_PAD`/`SDA_PAD`) |
| **P4-15** | Minor | `GPIO5` & `J3` Ties | `PINOUTS.md` §1.3 J4-22, §1.6 `J3` | Omitted carrier `R53` (10 kΩ PU to `+3V3`), `C14` (`0.1 µF`), and `0 Ω` ties `R2/R3/R6/R7/R8/R9` |
| **P4-16** | Minor | Datasheet Precision | `PINOUTS.md` §1.1, §1.5, §6.2; `SOURCES.md` | ES8311 without-MCLK status; `X1` active 1.8 V osc; LM66200 `2.5 A` `IMAX` (`4 A` pulsed); P4 v0.7 (v3.x) datasheet note |
| **CL-01** | High | P4C5 `J6` DSI Dir | `PINOUTS.md` §1.6 J6-2,3,5,6,8,9 | DSI lanes labelled `In / From adapter` instead of `Out / To adapter` (`In/out` BTA on `DSI_D0`) |
| **CL-02** | Medium | `SC2336 DVDD` | `PINOUTS.md` §2; `SOURCES.md` | False `SC2336 DVDD UNVERIFIED / 1.2 V` claim (`DVDD` internal LDO; FPC pins 23–24 tied to `AVDD`) |
| **CL-03** | Medium | `VRD1830MLX` Channel | `PINOUTS.md` §2 | Typo `VOUT1 = 3V0` instead of `VOUT2 = 3V0` (`VOUT1 = 1V8`) |
| **CL-04** | Medium | `TE` (`GPIO4`) & Silk | `PINOUTS.md` §1.3 J4-21, §3.3 J3-4/5 | Missing `1.8 V → 2.475 V VIH` warning on `TE` (`GPIO4`) and `LCD_TE`/`TP_RST` silkscreen notes |
| **CL-05** | Low | 10.1" Panel Variants | `PINOUTS.md` §3 | Stated only outline differs (`B005`/`BT003`/`BT006`/`BT008` also differ in cover glass & luminance) |
| **CL-06** | Low | Broken Cross-Ref | `PINOUTS.md` §3.1 | `adapter J2 (§3.2)` pointed to Adapter Power instead of `§1.6` |
| **CL-07** | Low | `TP_INT` `R9`/`R10` | `PINOUTS.md` §3.3 J3-2; `SOURCES.md` | Called `R9/R10` a divider / same net (`R9` is series 10 kΩ between `TP_INT` and `TP_INTo`; avoid P4 internal PD) |
| **CL-08** | Low | `J3` Phrasing | `PINOUTS.md` §3.3 | `unpopulated at J3` → `unconnected at J3` (plus `SY7200`/`SY7200A` shared dimming spec in `SOURCES.md`) |
| **AU-01** | High | Flex I2S Clock/Rate | `PINOUTS.md` §1.2, §4.1, §4.5, §5, App. #2; `flex.md`; `README.md`; `esp-idf-v6.0.2-i2s-esp32-p4.md` | Aligned `24.576 MHz` MCLK output, XVF3800 master, and `16 kHz`/`1.024 MHz` vs `48 kHz`/`3.072 MHz` bench check |
| **AU-02** | High | Resampling Math | `README.md`; `flex.md` | Fixed `1:2` playback interpolation error (`1:2` was for 24→48 kHz; 16→48 kHz is `1:3`, or none at 16 kHz) |
| **AU-03** | High | Flex DFU PID | `PINOUTS.md` §4.3 | Fixed DFU PID `001a` (USB 4-Mic Array) → `801c` |
| **AU-04** | Medium | Pin 7 `X0D13` Typo | `PINOUTS.md` §4.1, §4.2 | Clarified Figures 4 & 6 misprint `X0D13` on pin 7 (`X1D13` confirmed by Fig. 5 & GPIO wiki) |
| **AU-05** | Medium | Stale Flex `J3` Name | `README.md`; `SOURCES.md`; `esp-idf-v6.0.2-i2s-esp32-p4.md` | Replaced non-existent Flex `J3` designator with `20-pin header (U1)` / `pin 1` / `pins 5–6` |
| **AU-06** | Medium | Duplicate Figure 6 | `PINOUTS.md` §5 | Renumbered duplicate `Figure 6` (MAX98357) → `Figure 7` |
| **AU-07** | Medium | Broken `§4.4` Links | `PINOUTS.md` §1.4; `README.md` | Fixed `§4.4` (mic FPC) → `§4.5` (MCLK & clock direction) and updated `GPIO33` MCLK note |
| **AU-08** | Medium | `tpa3139d2.pdf` Pages | `README.md`; `SOURCES.md` | Fixed page count `10 pp` → `41 pp` |
| **AU-09** | Medium | Stale Branch Scripts | `README.md` | Removed merged-PR `decode-files.sh` / `swap-esphome.sh` branch instructions |
| **AU-10** | Medium | `R72`/`R73` & `I2S_SDA` | `PINOUTS.md` §1.1, §4 Fig. 5, §4.1 | Removed unverified `R72`/`R73` designators; noted `pinheader_1.png` `I2S_SDA`/`I2S_SCL` net typo |
| **AU-11** | Low | Pin 18 `X1D34` | `PINOUTS.md` §4 Fig. 5, §4.1; `flex.md` | Cited `respeaker_flex_xiao_gpio_control` (`GPI2`) and removed unverified `"internal DAC"` claim |
| **AU-12** | Low | `I2S_DATA1` Channels | `PINOUTS.md` §1.2 J2-30, §4.1; `README.md`; `flex.md` | Clarified stereo processed out (`ch0` = comms AEC, `ch1` = ASR) |
| **AU-13** | Low | `XIAO_D1` & 32-bit I2S | `PINOUTS.md` §4.2, §5; `flex.md`; `SOURCES.md` | Updated `XIAO_D1` wording (`header_pinout.jpg`) and MAX98357A native 32-bit spec (Fig. 7) |
| **AU-14** | Low | `SOURCES.md` Metadata | `sources/SOURCES.md` | Updated `flex.md`, `IN-SUBMODULES.md`, Espressif file byte sizes & `@linkedupbits` / `@Wkstr` attribution |
| **AU-15** | Info | Speaker `Re` & `GAIN` `49.9 kΩ` | `PINOUTS.md` §5, §6.1 | Added ~6.0–7.5 Ω DC resistance (`Re`) note and `49.9 kΩ` stereo PCB jumper resistor note |

---

## 3. Detailed Findings & Authoritative Citations

### 3.1 OSPTEK ESP32-P4C5 Dev Board, Core Board & Espressif Documentation

1. **`P4-01` (Critical) — `J4` Pins 6 and 8 Swapped (`+3V3` vs `GPIO54`)**
   - **Original issue:** `PINOUTS.md` §1.3 listed `J4-6 = GPIO54` and `J4-8 = +3V3`, and §1.4 referenced `GPIO54` at `(J4-6)`.
   - **Correction applied:** Corrected `J4-6 = +3V3` and `J4-8 = GPIO54` in `PINOUTS.md` §1.3, updated §1.4 to `(J4-8)`, and recorded this verification in `sources/SOURCES.md`.
   - **Citations:** `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf` (`引出IO` block, `J4`), `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.3.pdf` (`J4`), and carrier silkscreen (`docs/images/esp32-p4c5-board-front.png`; `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_UserGuide_EN_20260910.pdf` p. 1).

2. **`P4-02` (Critical) — ES8311 I2S0 `GPIO9` and `GPIO11` Directions Swapped**
   - **Original issue:** `PINOUTS.md` §1.3 (`J4-25`, `J4-26`, `J4-28`) and §1.4 stated `GPIO9 = In — I2S0 DIN (ES8311 → P4)` and `GPIO11 = Out — I2S0 DOUT (ES8311)`.
   - **Correction applied:** Corrected `GPIO9` (`J4-26`) to `Out — I2S0 DOUT (P4 → ES8311 DSDIN)`, `GPIO11` (`J4-28`) to `In — I2S0 DIN (ES8311 ASDOUT → P4)`, and updated the notes in `J4-25` and §1.4.
   - **Citations:** `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf` (`Audio CODEC` block, `U11 ES8311`: `I2S0_DSDIN` on `GPIO9` → `U11` pin 9 `DSDIN`; `I2S0_SDOUT` on `GPIO11` → `U11` pin 7 `ASDOUT`) and Everest Semiconductor ES8311 Datasheet (`DSDIN` = DAC Serial Data Input, `ASDOUT` = ADC Serial Data Output).

3. **`P4-03` (Critical) — High-Speed USB 2.0 OTG Falsely Attributed to `GPIO24/GPIO25`**
   - **Original issue:** `PINOUTS.md` §1.2 (`J2-33/34`), §1.4, and §1.7 (`USB-A`) stated `GPIO24/25` carry the HS USB 2.0 OTG interface through `U15 TS3USB221`.
   - **Correction applied:** Documented that HS USB 2.0 OTG (`USB1` and `J8` via `U15 TS3USB221ARSER`) connects to Core Board dedicated `DM/DP` (pins 48/49), whereas `GPIO24/25` (`USB1P1_N0/P0`) are broken out only on `J2-33/34` (defaulting to the internal USB Serial/JTAG PHY at reset until reconfigured via `IO_MUX`).
   - **Citations:** `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf` (`U4` pins 48–51, `TYPEC/USBA切换` `U15`), `vendor/osptek-esp32p4c5-core-board/pages/pin-definition_EN.md` (pins 48–51), and `sources/datasheets/esp32-p4-series-datasheet-v0.7.pdf` §2.3.4.

4. **`P4-04` (Critical) — Cross-File I2S Master/Slave, MCLK Frequency, and Bus Sample-Rate Contradiction**
   - **Original issue:** `sources/espressif/esp-idf-v6.0.2-i2s-esp32-p4.md` claimed `"XVF3800 in I2S-slave 16 kHz firmware ... internal MCLK derived from BCLK ... ESP32 is I2S master"`, while `PINOUTS.md`, `README.md`, and `sources/seeed-flex/flex.md` claimed `12.288 MHz` MCLK (UNVERIFIED) and a bus fixed at `48 kHz` (`3.072 MHz` BCLK), contradicting `sources/SOURCES.md` (`reSpeaker_Flex` Issue #2).
   - **Correction applied:** Reconciled all files (see also `AU-01`): XVF3800 is I2S master across all Flex I2S firmwares; MCLK (`X1D11`, pin 1) is an active **24.576 MHz** output; and `l16k2ch_v1.0.4` bus rate (`16 kHz` / `1.024 MHz` BCLK measured on `l48k2ch` in Issue #2 vs `48 kHz` / `3.072 MHz` BCLK on preinstalled Circular units) is flagged for bench verification with the P4 configured as I2S slave.
   - **Citations:** `https://github.com/respeaker/reSpeaker_Flex/issues/1` and `issues/2` (`@Wkstr`, `@linkedupbits`), `https://github.com/Wkstr/Respeaker-Flex-ESPHome-integration` (`packages/hardware.yaml`), `https://wiki.seeedstudio.com/respeaker_flex_xiao_udp_streaming/`, and MakerGuides / `vendor/xiaozhi-esp32/main/boards/seeed/xiao-esp32s3-respeaker-xvf3800/README.md`.

5. **`P4-05` (Major) — Undocumented Internal `P4 GPIO6 ↔ ESP32-C5 GPIO2` Connection**
   - **Original issue:** `PINOUTS.md` §1.3 (`J4-23`), §1.4, §3.3 (`J3-5`), and `esptool-boot-mode-esp32-p4.md` treated `GPIO6` as a display-only `TP_RST` pin.
   - **Correction applied:** Documented the internal `P4 GPIO6 ↔ ESP32-C5 GPIO2` connection across `PINOUTS.md` (§1.3 `J4-23`, §1.4, §3.3 `J3-5`, Appendix #10), `esptool-boot-mode-esp32-p4.md`, `README.md`, and `sources/SOURCES.md`, noting that `C5 GPIO2` is `MTMS` (a C5 JTAG/strapping pin with no chip boot-mode effect — C5 boot mode uses `GPIO26–28`) and tracking whether the C5 ESP-Hosted firmware (`2.13.1` now, factory `2.12.9`) drives `C5 GPIO2` as an open bench check.
   - **Citations:** `vendor/osptek-esp32p4c5-core-board/docs/ESP32-P4C5-Core_User Guide 20260521.pdf` p. 10, `vendor/osptek-esp32p4c5-core-board/images/c5-p4-connection.png`, and Espressif ESP32-C5 Series Datasheet (`MTMS` / `GPIO2` strapping & boot-mode tables).

6. **`P4-06` (Major) — Mischaracterization of `GPIO54`, `R28`, and `K1` (`ESP_RST` vs `BOOT`)**
   - **Original issue:** `PINOUTS.md` (`J4-6`/`J4-8`, §1.4, §1.7 `RESET button`) and `sources/SOURCES.md` described `GPIO54` as tied into the `C6/C5 BOOT` selection network with function `UNVERIFIED`, and described `K1` as driving `RST_P4` only.
   - **Correction applied:** Documented `GPIO54 = C5CHIP_PU` (C5 reset/enable) and `R28 (0R)` tying `GPIO54` to `U10` `4B1` (`4A = ESP_RST` **RESET** mux, not `BOOT`), and updated `K1` to show it pulls `ESP_RST` low into `U10` `4A` (resetting P4 via `R29 0R` onto `RST_P4` — where `R10` 10 kΩ pull-up and `C23` 1 µF sit — when `S1` = UP, and C5 via `GPIO54` / `R28 0R` when `S1` = DOWN).
   - **Citations:** `vendor/osptek-esp32p4c5-core-board/docs/ESP32-P4C5-Core_User Guide 20260521.pdf` p. 10, `c5-p4-connection.png`, and `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf` (`P4/C6下载切换` `U10`, `R28`, `K1`).

7. **`P4-07` (Major) — Figure 1 Header Orientation (`J2` / `J4` Left vs Right)**
   - **Original issue:** `PINOUTS.md` Figure 1 caption and §§1.2–1.3 headings called `J2` the "upper" header and `J4` the "lower" header.
   - **Correction applied:** Updated Figure 1 and §§1.2–1.3 to state that with USB ports at the top, **`J4` is the left 2×17 header and `J2` is the right 2×17 header** (noting "lower"/"upper" applies to the schematic symbols).
   - **Citations:** `docs/images/esp32-p4c5-board-front.png` and `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_UserGuide_EN_20260910.pdf` p. 1.

8. **`P4-08` (Major) — False Claim That `GPIO35` Selects Flash Voltage**
   - **Original issue:** `sources/espressif/esptool-boot-mode-esp32-p4.md` stated `GPIO35` `"selects the boot mode / flash voltage behaviour"`.
   - **Correction applied:** Clarified `GPIO35–GPIO38` select **Chip Boot Mode** only, and `VDDO_FLASH` voltage is controlled by eFuse `EFUSE_0PXA_TIEH_SEL_0`.
   - **Citations:** `sources/datasheets/esp32-p4-series-datasheet-v0.7.pdf` §§3.1–3.2 (Tables 3-3 & 3-4) and `https://docs.espressif.com/projects/esptool/en/latest/esp32p4/advanced-topics/boot-mode-selection.html`.

9. **`P4-09` (Major) — `ESP32-P4NRW32X` Part Number Falsely Marked `UNVERIFIED`**
   - **Original issue:** `PINOUTS.md` §1, Appendix #10, and `sources/SOURCES.md` marked the `ESP32-P4NRW32` vs `ESP32-P4NRW32X` suffix `UNVERIFIED`.
   - **Correction applied:** Documented **`ESP32-P4NRW32X`** (chip revision v3.x, 400 MHz) in `PINOUTS.md` §1 and removed the stale open item from Appendix #10 and `sources/SOURCES.md`.
   - **Citations:** `vendor/osptek-esp32p4c5-core-board/docs/ESP32-P4C5-Core_User Guide 20260521.pdf` (pp. 1, 4, 13), `vendor/osptek-esp32p4c5-core-board/images/product.png`, `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_UserGuide_EN_20260910.pdf` (p. 1), and `vendor/osptek-esp32p4c5-core-board/README_EN.md` line 37.

10. **`P4-10` (Major) — `GPIO14–19` P4↔C5 SDIO Falsely Marked `UNVERIFIED`**
    - **Original issue:** `PINOUTS.md` §1.4 and `sources/SOURCES.md` called `GPIO14–19` `"presumably ... P4↔C5 SDIO — UNVERIFIED"`.
    - **Correction applied:** Marked `GPIO14–19` as verified internal P4↔C5 SDIO (`D0–D3, CLK, CMD` ↔ C5 `GPIO8, 7, 14, 13, 9, 10`) in `PINOUTS.md` §1.4 and `sources/SOURCES.md`.
    - **Citations:** `vendor/osptek-esp32p4c5-core-board/docs/ESP32-P4C5-Core_User Guide 20260521.pdf` p. 10 and `vendor/osptek-esp32p4c5-core-board/images/c5-p4-connection.png`.

11. **`P4-11` (Minor) — `GPIO36` Role (`J2-21`)**
    - **Original issue:** `PINOUTS.md` §1.2 `J2-21` and §1.4 described `GPIO36` as `"Debug / auto-download"`.
    - **Correction applied:** Corrected to `"Strapping (Download Boot)"` with `R24 (10 kΩ)` pull-up to `+3V3` only (not wired to `CH343P`/`U7`/`U10` auto-download).
    - **Citations:** `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf` (`USB TO UART` / `U4`, `R24`).

12. **`P4-12` (Minor) — `C5_IO28/27/26/25` (`J4-9..12`)**
    - **Original issue:** `PINOUTS.md` §1.3 omitted `R55 (0R)` on `J4-9`, implied `R56` selects `J4-12` on P4C5, marked `3.3 V*` UNVERIFIED, and omitted C5 strapping status.
    - **Correction applied:** Verified `3.3 V` domain, marked `C5_IO28/27/26/25` as C5 strapping pins, noted `R54` and `R55` (`0R`) are populated to `C6/C5_BOOT` while `R56` (`0R`) is the unpopulated C6-only option on V1.5 P4C5.
    - **Citations:** `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf`, `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_UserGuide_EN_20260910.pdf` p. 5, `vendor/osptek-esp32p4c5-core-board/pages/pin-definition_EN.md` pins 6–9, and `vendor/osptek-esp32p4c5-core-board/images/block-diagram.png`.

13. **`P4-13` (Minor) — `GPIO0` Boot Note, Free-GPIO List (`34, 35`), and `GPIO1/3` `LP_GPIO`**
    - **Original issue:** `PINOUTS.md` §1.3 `J4-7` claimed `GPIO0` has `"boot-related behaviour"`, §1.4 listed `34, 35` as free GPIOs (contradicting §1.2), and only `GPIO2` was noted as `LP_GPIO`.
    - **Correction applied:** Corrected `GPIO0` (`LP_GPIO0 / XTAL_32K_N`, not a strapping pin), removed `34, 35` from the free-GPIO list (adding `0`), and noted `GPIO1/2/3` are all `LP_GPIO`s (`GPIO3` = `MTDI`).
    - **Citations:** `sources/datasheets/esp32-p4-series-datasheet-v0.7.pdf` §3 & Table 2-3, and `vendor/osptek-esp32p4c5-core-board/pages/pin-definition_EN.md` pins 16–18, 88.

14. **`P4-14` (Minor) — `GPIO32/33` I3C Peripheral**
    - **Original issue:** `PINOUTS.md` §1.2 `J2-25/26` marked P4 I3C support `UNVERIFIED`.
    - **Correction applied:** Noted `I3C_MST_SCL_PAD` / `I3C_MST_SDA_PAD` are verified in ESP32-P4 datasheet Table 2-8.
    - **Citations:** `sources/datasheets/esp32-p4-series-datasheet-v0.7.pdf` Tables 2-3 & 2-8 (p. 28).

15. **`P4-15` (Minor) — `GPIO5` On-Board Pull-Up (`R53`/`C14`) & `J3` `0 Ω` Ties**
    - **Original issue:** `PINOUTS.md` §1.3 `J4-22` and §1.6 `J3` omitted carrier `R53`/`C14` and the `0 Ω` series ties to `J3`.
    - **Correction applied:** Documented `R53` (10 kΩ PU to `+3V3`) + `C14` (`0.1 µF` to GND) on `GPIO5` (`R2 0R`) and `R2/R3/R6/R7/R8/R9` (`0R`) tying `J3` to `GPIO5/4/21/7/8/6` (noting `R53` reverse-biases adapter `D2` when Hi-Z).
    - **Citations:** `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf` (`MIPI DSI` block, `J3`).

16. **`P4-16` (Minor) — Component & Datasheet Precision**
    - **Original issue:** `PINOUTS.md` called `X1` a passive crystal, called LM66200 `2.5 A` `"absolute maximum"`, stated ES8311 ACK-without-MCLK without noting it is unverified locally, and `SOURCES.md` did not clarify that `esp32-p4-series-datasheet-v0.7.pdf` is the current rev v3.x series datasheet (distinct from the older EOL chip-revision-v1.3 datasheet linked in OSPTEK's README).
    - **Correction applied:** Marked ES8311 I2C ACK behaviour with MCLK stopped as UNVERIFIED locally (no ES8311 datasheet in repo; startup guidance and field reports disagree — verify on the bench if needed); clarified `X1` is an active 1.8 V crystal oscillator; clarified LM66200 `2.5 A` is `IMAX` max continuous switch current (`4 A` pulsed abs. max); and clarified in `SOURCES.md` that `v0.7` (2026-07-14) is the current v3.x Series datasheet covering `ESP32-P4NRW16X` / `ESP32-P4NRW32X` (not superseded by the EOL chip-revision-v1.3 datasheet line).
    - **Citations:** `ESP32-P4C5-Module_Schematic_V1.5.pdf` (`X1`), TI LM66200 Datasheet, and `sources/datasheets/esp32-p4-series-datasheet-v0.7.pdf` (cover, Table 1-1 p. 11, Revision History p. 101).

---

### 3.2 SC2336 Camera & OSPTEK 10.1" MIPI-DSI LCD + Adapter Board

17. **`CL-01` (High) — `P4C5 J6` MIPI-DSI Signal Directions Reversed**
    - **Original issue:** `PINOUTS.md` §1.6 (`J6` pins 2, 3, 5, 6, 8, 9) listed `DSI_D1_N/P`, `DSI_CLK_N/P`, and `DSI_D0_N/P` as `In` / `From adapter J2-x`.
    - **Correction applied:** Corrected pins 2, 3, 5, 6 to `Out` / `To adapter J2-x`, and pins 8, 9 (`DSI_D0_N/P`) to `Out (In/out for BTA readback)` / `To adapter J2-8/9`.
    - **Citations:** `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf` (`U4` → `J6`), `vendor/osptek-display-10.1inch/versions/YDP1010BT006-V1/adapter/PCB-10.1-P4-adapter-V1.1.pdf` (`J2` → `J1`), and `JD9366TC_DS_V0.01_20220426.pdf` §§7.1, 12.3.2.

18. **`CL-02` (Medium) — `SC2336 DVDD` Falsely Marked `UNVERIFIED` / `1.2 V`**
    - **Original issue:** `PINOUTS.md` §2 and `sources/SOURCES.md` claimed `SC2336 DVDD` voltage was `UNVERIFIED` (`1.2 V` on secondary schematics).
    - **Correction applied:** Documented that `DVDD` is supplied by an internal on-chip LDO (`DVDD 内供`), `ESP32-P4-Camera_Spec.pdf` lists `DVDD: NC` with FPC pins 23–24 tied to `AVDD 2.8V`, and `J1-23` `1V5` is unpowered/floating on the P4C5 carrier (for OV2710 compatibility).
    - **Citations:** `vendor/osptek-esp32p4c5/docs/SC2336_Datasheet_V0.7.pdf` pp. 2, 8 (`表 1-1`), `vendor/osptek-esp32p4c5/docs/ESP32-P4-Camera_Spec.pdf` p. 3 (`docs/images/sc2336-camera-module-pinout-chapter-3.png`), `ESP32-P4C5-Module_Schematic_V1.5.pdf` (`J1`), and `vendor/osptek-camera-sc2336/docs/SCH_OV2710&SC2336摄像头转接板V1.1_2026-10-13.pdf`.

19. **`CL-03` (Medium) — `VRD1830MLX` Channel Typo (`VOUT1` vs `VOUT2`)**
    - **Original issue:** `PINOUTS.md` §2 wrote `(U1 VRD1830MLX VOUT1 = 3V0)`.
    - **Correction applied:** Corrected to `U1 VRD1830MLX VOUT2 = 3V0` (`VOUT1 = 1V8`).
    - **Citations:** `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf` (`MIPICSI` block `U1`: pin 4 `VOUT1` = `1V8`, pin 6 `VOUT2` = `3V0`).

20. **`CL-04` (Medium) — `TE` (`GPIO4`) Missing `VIH` Warning & Adapter `J3-4/5` Silkscreen Labels**
    - **Original issue:** `PINOUTS.md` §1.3 (`J4-21`) and §3.3 (`J3-4`) omitted the 1.8 V-into-2.475 V `VIH` out-of-spec warning on `TE` (`GPIO4`) and omitted physical silkscreens `LCD_TE` (`J3-4`) and `TP_RST` (`J3-5`).
    - **Correction applied:** Added the `1.8 V → 2.475 V VIH` warning (noting `avoid_tearing = false` in OSPTEK examples) and documented silkscreens `LCD_TE` (`J3-4`) and `TP_RST` (`J3-5`).
    - **Citations:** `vendor/osptek-display-10.1inch/versions/YDP1010BT006-V1/adapter/PCB-10.1-P4-adapter-V1.1.pdf`, `JD9366TC_DS_V0.01_20220426.pdf` Table 12.2 (p. 172), `sources/datasheets/esp32-p4-series-datasheet-v0.7.pdf` Table 5-4 (p. 89), `docs/images/display-adapter-board-photo-bt008.png`, and `vendor/osptek-display-10.1inch/examples/esp32p4-idf5-jd9366-mipi-lvgl-port-lvgl9/main/main.c:247`.

21. **`CL-05` (Low) — 10.1" Panel Variant Differences**
    - **Original issue:** `PINOUTS.md` §3 stated `"only the outline differs"` across `B005`/`BT003`/`BT006`/`BT008` and implied the `500` vs `350/300` luminance discrepancy applied generically.
    - **Correction applied:** Clarified cover glass/outline and luminance for each variant (`B005` bare 140.36×226.96×2.37 mm, 350/300 cd/m²; `BT003` & `BT008` share 160.00×250.00×3.64 mm at 350/300 [300/250 in §5] vs 500/450 cd/m²; `BT006` 148.00×235.00×3.64 mm with the §1 `500` vs §4.1 `350/300` inconsistency).
    - **Citations:** `vendor/osptek-display-10.1inch/versions/YDP1010B005-V1/datasheets/YDP1010B005-V1.pdf`, `YDP1010BT003-V1/datasheets/YDP1010BT003-V1.pdf`, `YDP1010BT006-V1/datasheets/YDP101BT006-V1.pdf`, and `YDP1010BT008-V1/datasheets/YDP1010BT008-V1.pdf`.

22. **`CL-06` (Low) — Broken Cross-Reference `(§3.2)`**
    - **Original issue:** `PINOUTS.md` §3.1 linked `adapter J2 (§3.2)` instead of `§1.6`.
    - **Correction applied:** Fixed `(§3.2)` → `(§1.6)`.
    - **Citations:** `PINOUTS.md` §1.6 and §3.2.

23. **`CL-07` (Low) — `TP_INT` `R9`/`R10` Circuit Description**
    - **Original issue:** `PINOUTS.md` §3.3 (`J3-2`) called `TP_INTo` `"same net as TP_INT"` / `"R9/R10 midpoint"`, and `sources/SOURCES.md` called it `"the TP_INT divider"`.
    - **Correction applied:** Clarified `R10 (10 kΩ)` pulls `TP_INT` to GND while `R9 (10 kΩ)` is **in series** between `TP_INT` and `TP_INTo` (`J3-2`), and warned not to enable ESP32-P4's ~45 kΩ internal pull-down on `GPIO21`.
    - **Citations:** `vendor/osptek-display-10.1inch/versions/YDP1010BT006-V1/adapter/PCB-10.1-P4-adapter-V1.1.pdf` (`R9`, `R10`, `J1-36`, `J3-2`).

24. **`CL-08` (Low) — `unpopulated at J3` Phrasing & `SY7200`/`SY7200A` Dimming Spec**
    - **Original issue:** `PINOUTS.md` §3.3 wrote `unpopulated at J3`, and `SOURCES.md` implied `SY7200` vs `SY7200A` dimming spec remained unanswered.
    - **Correction applied:** Replaced `unpopulated at J3` with `unconnected at J3` and noted in `SOURCES.md` that `SY7200` and `SY7200A` share the 20 kHz–1 MHz dimming spec per Silergy docs (only physical chip marking / 25 kHz linearity remain on the bench).
    - **Citations:** `vendor/osptek-esp32p4c5/docs/ESP32-P4C5-Module_Schematic_V1.5.pdf`, `docs/images/esp32-p4c5-board-front.png`, and `sources/datasheets/sy7200a-datasheet.pdf` pp. 1, 3.

---

### 3.3 reSpeaker Flex XVF3800, Adafruit MAX98357 Stereo, Speakers & Cross-Doc Consistency

25. **`AU-01` (High) — I2S Bus Rate, `24.576 MHz` MCLK Output & Master/Slave Alignment**
    - **Original issue:** `PINOUTS.md` (§1.2, §4.1, §4.5, §5, Appendix #2), `sources/seeed-flex/flex.md`, `README.md`, and `sources/espressif/esp-idf-v6.0.2-i2s-esp32-p4.md` retained pre-Issue-#2 claims (`12.288 MHz` MCLK UNVERIFIED, fixed `48 kHz` / `3.072 MHz` BCLK, master/slave unsettled, or ESP32 master).
    - **Correction applied:** Aligned all files with `reSpeaker_Flex` Issues #1 and #2: XVF3800 is I2S master across all Flex I2S firmwares, `X1D11` (pin 1) outputs **24.576 MHz**, and bench check #2 specifically resolves `16 kHz` (`1.024 MHz` BCLK) vs `48 kHz` (`3.072 MHz` BCLK) on `l16k2ch_v1.0.4`.
    - **Citations:** `https://github.com/respeaker/reSpeaker_Flex/issues/1`, `issues/2` (`@Wkstr`, `@linkedupbits`), `Wkstr/Respeaker-Flex-ESPHome-integration` (`packages/hardware.yaml`), `https://wiki.seeedstudio.com/respeaker_flex_xiao_udp_streaming/`, and MakerGuides / `vendor/xiaozhi-esp32/main/boards/seeed/xiao-esp32s3-respeaker-xvf3800/README.md`.

26. **`AU-02` (High) — Playback Resampling Ratio (`1:2` vs `1:3`)**
    - **Original issue:** `README.md` and `sources/seeed-flex/flex.md` claimed `16 kHz ↔ 48 kHz` requires `"3:1 averaging on record, 1:2 interpolation on playback, per the MakerGuides tutorial"`.
    - **Correction applied:** Clarified that MakerGuides used `1:2` only for **24 kHz** OpenAI audio → 48 kHz (`24 × 2 = 48`), whereas `16 kHz ↔ 48 kHz` requires **`3:1 / 1:3`** (and no resampling is needed if `l16k2ch_v1.0.4` clocks at `16 kHz`).
    - **Citations:** MakerGuides (`https://github.com/maet3608/voice-assistant-respeaker-flex-xvf3800`, `config.h` / `audio.cpp`: `streamRate = 24000`, `busRate = 48000`).

27. **`AU-03` (High) — Wrong USB DFU Product ID (`001a` vs `801c`)**
    - **Original issue:** `PINOUTS.md` §4.3 listed Flex USB DFU as `(VID 2886, PID 001a)`.
    - **Correction applied:** Corrected to `PID 801c` (noting Seeed's wiki `001a` screenshot was copied from the sibling USB 4-Mic Array).
    - **Citations:** MakerGuides (`https://www.makerguides.com/voice-assistant-respeaker-flex-xvf3800-and-xiao-esp32s3/` `dfu-util -l`: `Found DFU: [2886:801c]`).

28. **`AU-04` (Medium) — Header Pin 7 `X0D13` Photo Typo vs `X1D13`**
    - **Original issue:** `PINOUTS.md` §4.2 claimed Figure 4 labels pin 7 `X1D13`.
    - **Correction applied:** Clarified Figure 4 (`header_pinout.jpg`) and Figure 6 (`pinheader_2.jpg`) print **`X0D13`** on pin 7 as a Seeed photo-label typo for **`X1D13`** (`GPI1`), confirmed by Figure 5 (`pinheader_1.png`), `respeaker_flex_xiao_gpio_control`, and the XVF3800 QF60B pinout.
    - **Citations:** `docs/images/header_pinout.jpg`, `docs/images/pinheader_2.jpg`, `docs/images/pinheader_1.png`, `https://wiki.seeedstudio.com/respeaker_flex_xiao_gpio_control/` (upstream markdown: `Seeed-Studio/wiki-documents` `sites/en/docs/Sensor/reSpeaker_flex/reSpeaker_flex_gpio.md` lines 56–60), and `sources/datasheets/xvf3800-datasheet-v3.2.1.md` Table 4.1 (pin 32 = `X1D13`; `X0D13` not pinned out).

29. **`AU-05` (Medium) — Non-Existent Flex Header Designator `J3`**
    - **Original issue:** `README.md`, `sources/SOURCES.md`, and `sources/espressif/esp-idf-v6.0.2-i2s-esp32-p4.md` referred to the Flex 20-pin header as `J3` / `J3-1` / `J3-5/6`.
    - **Correction applied:** Replaced all Flex `J3` references with `20-pin header (U1)` / `pin 1` / `pins 5–6`.
    - **Citations:** `docs/images/pinheader_1.png` (20-pin header `U1`), Seeed Flex wiki (`"Pin Header"` / `"XMOS 3800 IO Headers"` in `reSpeaker_flex_intro.md`), and MakerGuides (`"20-Pin Header"`).

30. **`AU-06` (Medium) — Duplicate `Figure 6` Caption**
    - **Original issue:** `PINOUTS.md` had two `Figure 6` captions (Flex core board overview and Adafruit MAX98357 Stereo).
    - **Correction applied:** Renumbered the MAX98357 caption in `PINOUTS.md` §5 to `Figure 7`.
    - **Citations:** `PINOUTS.md` §4 and §5.

31. **`AU-07` (Medium) — Broken `§4.4` Cross-References**
    - **Original issue:** `PINOUTS.md` §1.4 and `README.md` linked `§4.4` (24-pin mic FPC) instead of `§4.5` (MCLK & clock direction).
    - **Correction applied:** Updated both references to `§4.5` and updated the `GPIO33` MCLK note.
    - **Citations:** `PINOUTS.md` §§4.4–4.5.

32. **`AU-08` (Medium) — Wrong Page Count for `tpa3139d2.pdf`**
    - **Original issue:** `README.md` and `sources/SOURCES.md` listed `tpa3139d2.pdf` as `10 pp`.
    - **Correction applied:** Corrected to `41 pp` in both files.
    - **Citations:** `pdfinfo sources/datasheets/tpa3139d2.pdf` (`Pages: 41`, TI `SLOS810A`).

33. **`AU-09` (Medium) — Stale Pre-Merge Branch / Missing Script Instructions**
    - **Original issue:** `README.md` described pending submodule swaps by `decode-files.sh` on `flex-only-cleanup` and `swap-esphome.sh` on `esphome-new-repo`.
    - **Correction applied:** Removed the obsolete pre-merge script/branch sentences from `README.md`.
    - **Citations:** `git log` (PRs #3 and #4 merged to `main`; scripts absent on `main`).

34. **`AU-10` (Medium) — Unverified `R72`/`R73` Designators & `pinheader_1.png` Net Typo**
    - **Original issue:** `PINOUTS.md` (§1.1, §4 Fig. 5, §4.1 pins 5–6) cited `R72`/`R73` for the Flex I2C pull-ups and omitted the `I2S_SDA`/`I2S_SCL` net-label typo in `pinheader_1.png`.
    - **Correction applied:** Removed `R72`/`R73` (stating `"4.7 kΩ pull-ups to VDDIO on board"`) and noted the `I2S_SDA`/`I2S_SCL` net typo in Figure 5 and §4.1.
    - **Citations:** `docs/images/pinheader_1.png` (`U1` pins 5–6 show `4.7K` resistors with no `R72`/`R73` reference designators and nets `I2S_SDA`/`I2S_SCL`).

35. **`AU-11` (Low) — Pin 18 (`X1D34`) `"feeding the internal DAC"` Claim**
    - **Original issue:** `PINOUTS.md` (§4 Fig. 5, §4.1 pin 18) and `sources/seeed-flex/flex.md` stated Figure 5 labels pin 18 as `"an output feeding the internal DAC"` and omitted `respeaker_flex_xiao_gpio_control`.
    - **Correction applied:** Cited `respeaker_flex_xiao_gpio_control` (`Input (RO) | Floating / GPI2`) and noted `pinheader_1.png` labels only net `I2S_DATA2` without evidence it feeds the internal DAC.
    - **Citations:** `docs/images/pinheader_1.png` and `https://wiki.seeedstudio.com/respeaker_flex_xiao_gpio_control/` (upstream markdown: `Seeed-Studio/wiki-documents` `sites/en/docs/Sensor/reSpeaker_flex/reSpeaker_flex_gpio.md` lines 56–60).

36. **`AU-12` (Low) — Pin 19 (`I2S_DATA1`) Stereo Channel Mapping**
    - **Original issue:** `PINOUTS.md` (§1.2 `J2-30`, §4.1 pin 19) described `I2S_DATA1` only as `"Left slot = mono mic"`.
    - **Correction applied:** Clarified `"Stereo processed out: ch0 (left) = comms (AEC), ch1 (right) = ASR (MakerGuides uses slot 1)"` across `PINOUTS.md`, `README.md`, and `flex.md`.
    - **Citations:** `reSpeaker_Flex` Issue #2, `Wkstr/Respeaker-Flex-ESPHome-integration`, and MakerGuides `config.h` (`micChannel = 1`).

37. **`AU-13` (Low) — `XIAO_D1` Wording & MAX98357 32-Bit Slot Spec**
    - **Original issue:** `PINOUTS.md` §4.2 and `flex.md` stated `"no source mentions D1 on the Flex at all"`, and `PINOUTS.md` §5 marked 32-bit I2S slots `UNVERIFIED`.
    - **Correction applied:** Updated `XIAO_D1` to note it is labelled `XIAO_D1` in `header_pinout.jpg` (omitted from 4-pin header, no documented on-board connection), and clarified MAX98357A explicitly specifies 16/24/32-bit I2S slots in datasheet Fig. 7 (only combined P4+Flex+amp bench test pending).
    - **Citations:** `docs/images/header_pinout.jpg` and Maxim/Analog MAX98357A Datasheet (`P6513 MAX98357A-MAX98357B.pdf`) p. 6 & Fig. 7 (p. 23).

38. **`AU-14` (Low) — `sources/SOURCES.md` File Sizes & Issue #2 Attribution**
    - **Original issue:** `sources/SOURCES.md` listed `flex.md` size as `—`, `IN-SUBMODULES.md` as `2,755 B` (actual `2,687 B`), and attributed Flex Issue #2 measurements to `@Wkstr` alone.
    - **Correction applied:** Updated exact byte counts (`wc -c`) for `flex.md`, `IN-SUBMODULES.md` (`2,687 B`), `esp-idf-v6.0.2-i2s-esp32-p4.md`, and `esptool-boot-mode-esp32-p4.md`, and credited `@linkedupbits` for Issue #2 oscilloscope measurements and `@Wkstr` for the follow-up breakdown.
    - **Citations:** `wc -c` outputs and `https://github.com/respeaker/reSpeaker_Flex/issues/2`.

39. **`AU-15` (Info) — Speaker DC Resistance (`Re`) & MAX98357 Stereo `49.9 kΩ` Jumpers**
    - **Original issue:** `PINOUTS.md` §6.1 stated a multimeter reads `"~8 Ω"` across an 8 Ω speaker, and §5 did not note the stereo board's `49.9 kΩ` gain resistors (`pinouts-stereo.md` text copy-pastes `100K` from mono).
    - **Correction applied:** Clarified `~6.0–7.5 Ω` DC resistance (`Re`) for an 8 Ω nominal voice coil in §6.1 and noted the stereo PCB's `49.9 kΩ` (`R1`/`R3`) jumper resistors in §5.
    - **Citations:** `https://github.com/adafruit/Adafruit-MAX98357-I2S-Amp-Breakout/blob/master/Adafruit%20MAX98357%20Breakout%20-%20Stereo%20rev%20B.sch` (`R1`/`R3 = 49.9K` on shared `GAIN` jumper `SJ1`, `R2 = 370K`, `R4 = 487K`).

---

## 4. Remaining Physical Bench Verification Checklist

All documentation-level discrepancies against vendor schematics, datasheets, images, and firmware sources are resolved above. Only physical hardware measurements that require probing assembled units remain open (tracked in `PINOUTS.md` Appendix and `sources/SOURCES.md`):

1. Scope Flex `BCLK` (pin 20) and `LRCK` (pin 2) with P4 in I2S slave mode running `respeaker_flex_i2s_l16k2ch_v1.0.4.bin` (`16 kHz / 1.024 MHz` vs `48 kHz / 3.072 MHz`), and confirm `24.576 MHz` MCLK output on pin 1 with P4 GPIO Hi-Z.
2. Check whether the C5 ESP-Hosted firmware (`2.13.1` now, factory `2.12.9`) drives `C5 GPIO2` (internally wired to `P4 GPIO6` / `TP_RST`).
3. Measure live camera `J1` pin 24 voltage (`AVDD2V8` vs `3V0`), adapter `J3-2` (`TP_INTo`) idle voltage (`~1.6–1.8 V`), Flex `pin 11` `VDDIO` (`~3.3 V`), and system peak current (`5 V / 3 A` check).
4. Inspect physical 10.1" panel label (`B005` vs `BT003`/`BT006`/`BT008`), physical boost IC marking (`SY7200` vs `SY7200A`) + `25 kHz` PWM dimming linearity, Flex `D2` reset continuity, `XIAO_D1` board trace, Flex TPA3139D2 output wiring (`PBTL` vs single-channel `BTL`) / 5 V headroom, and combined P4 + Flex + MAX98357 32-bit I2S audio integration.
