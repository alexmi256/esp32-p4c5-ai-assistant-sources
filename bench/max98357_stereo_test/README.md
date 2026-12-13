# Isolated Dual MAX98357A Stereo Playback Test (Stage 3B — Issue #21)

Standalone ESP-IDF utility to validate the Adafruit Dual MAX98357A stereo Class-D amplifier and 2× 3 W / 8 Ω speakers on `I2S_NUM_1` in complete isolation before connecting the reSpeaker Flex XVF3800.

## Safety — Read Before Powering On

- **Keep the reSpeaker Flex COMPLETELY UNPLUGGED** from `GPIO27` / `GPIO28` / `GPIO30`. This utility temporarily runs `I2S_NUM_1` as **`I2S_ROLE_MASTER`** — connecting the Flex while this firmware is flashed causes `BCLK` / `LRCK` output-vs-output contention.
- **Stage 3B → 3C transition rule:** Do **not** reconnect the reSpeaker Flex until Stage 3C flashes `I2S_ROLE_SLAVE` firmware onto the ESP32-P4.
- **Power:** Intended for a dedicated **5 V / 3 A** supply feed to MAX98357 `VIN` + common star `GND` (never power full-volume external loads from P4C5 `J2`/`J4` pins 1–2). The default tone level is capped at **`-18 dBFS`** (~25–50 mA stereo draw at 9 dB gain) so initial wiring checks are gentle; raise `TONE_AMPLITUDE_DBFS` only when powered by the dedicated 5 V / 3 A supply feed.
- **BTL outputs:** Never connect either speaker wire to `GND` or into another amplifier.
- **Preserves NVS:** Never touches NVS and flashes with `idf.py flash` (not `merged-binary.bin` at `0x0`), preserving stored XiaoZhi Wi-Fi credentials and activation state.

## Wiring (Stage 3B Isolated Test Only — Flex Unplugged)

| MAX98357 Pin / Terminal | Connection | Notes |
|---|---|---|
| `Vin` | Dedicated 5 V PSU feed (`2.5–5.5 V`, abs max `5.5 V`) | Never power full-load audio from P4C5 `J2`/`J4` pins 1–2 |
| `GND` | Solid star `GND` ↔ P4C5 `J2-3` / `J2-4` | Short, solid common ground (prevents raspy distortion) |
| `BCLK` | P4 `GPIO27` (`J2-32`) | Temporary master clock (`1.024 MHz`) |
| `LRC` | P4 `GPIO28` (`J2-29`) | Temporary master word select (`16.000 kHz`) |
| `DIN` | P4 `GPIO30` (`J2-27`) | 32-bit stereo I2S TX data |
| `GAIN` | Unconnected (`3`/`9`/`15` pads OPEN) | `9 dB` default gain (latched at power-up) |
| Back `"Close for 3V"` jumper | **OPEN** | Required at 5 V so right channel stays Right-only |
| `− LEFT +`, `− RIGHT +` | One 3 W / 8 Ω speaker per block | BTL — never tie either lead to `GND` |

## Test Sequence (Repeating Loop)

Runs at **`16,000 Hz` / 32-bit stereo Philips I2S** (`1.024 MHz` BCLK, `64× LRCK`, `.mclk = I2S_GPIO_UNUSED`), matching the exact Stage 3A (`#20`) Flex bus rate:

1. **LEFT ONLY** (2.0 s) — `440 Hz` (A4) sine wave at `-18 dBFS`
2. **Silence** (0.5 s) — continuous zeros streamed (avoids start/stop pops)
3. **RIGHT ONLY** (2.0 s) — `660 Hz` (E5) sine wave at `-18 dBFS`
4. **Silence** (0.5 s) — continuous zeros streamed
5. **BOTH STEREO** (2.0 s) — `440 Hz` Left + `660 Hz` Right at `-18 dBFS`
6. **Silence** (2.0 s) — pause before next cycle

## Build, Flash & Monitor

Ensure slide switch **`S1 = UP`** (ESP32-P4) on the P4C5 and connect USB-C to **`J7`** (rightmost port):

```bash
source /opt/esp-idf/export.sh
cd bench/max98357_stereo_test
idf.py set-target esp32p4
idf.py build
idf.py -p /dev/ttyACM0 flash monitor
```
