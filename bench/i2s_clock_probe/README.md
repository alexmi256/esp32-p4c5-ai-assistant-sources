# Passive ESP32-P4 PCNT I2S Clock Probe (Stage 3A)

Standalone ESP-IDF utility to measure the reSpeaker Flex XVF3800 `I2S_BCLK` and `I2S_LRCK` frequencies using the ESP32-P4 hardware Pulse Counter (`PCNT`) peripheral — no oscilloscope or logic analyzer required.

## Safety

- `GPIO27` (`J2-32`) and `GPIO28` (`J2-29`) are configured strictly as `GPIO_MODE_INPUT` with internal pull-downs enabled, preventing any clock contention with the XVF3800.
- Flash this firmware **before** connecting any jumper wires between the reSpeaker Flex and the ESP32-P4C5.
- Leave Flex `U1-1` (`MCLK`, active `24.576 MHz` output) **unconnected**.
- Uses `idf.py flash` (never erases or touches `nvs`), preserving stored XiaoZhi Wi-Fi credentials and activation state.

## Wiring (Stage 3A Probe Only)

| Flex `U1` Pin | Signal | P4C5 `J2` Pin |
|---|---|---|
| `U1-20` (`I2S_BCLK`) | Bit clock (Flex out) | `J2-32` (`GPIO27`) |
| `U1-2` (`I2S_LRCK`) | Word select (Flex out) | `J2-29` (`GPIO28`) |
| `U1-4` / `8` / `12` / `17` | `GND` | `J2-3` or `J2-4` (`GND`) |

## Build, Flash & Monitor

Ensure slide switch **`S1 = UP`** (ESP32-P4) on the P4C5 and connect USB-C to **`J7`** (rightmost port):

```bash
source /opt/esp-idf/export.sh
cd bench/i2s_clock_probe
idf.py set-target esp32p4
idf.py build
idf.py -p /dev/ttyACM0 flash monitor
```
