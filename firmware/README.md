# Firmware

## ESP32-C5 co-processor — ESP-Hosted 2.13.1

`ESP32-C5_ESP-Hosted_v2.13.1_merged_0x0.bin` is the merged ESP-Hosted-MCU
slave image for the OSPTEK ESP32-P4C5's ESP32-C5 co-processor.

- **Source:** `espressif/esp-hosted-mcu` tag `v2.13.1`
  (commit `0e8d0e3f0c2723deaf15441200cb4d8c53fea230`)
- **ESP-IDF:** `v6.1.1`
- **Target:** `esp32c5`
- **Transport:** SDIO, 4-bit, high speed 40 MHz, streaming mode
- **Flash:** 4 MB, DIO, 80 MHz
- **Layout:** bootloader `0x2000`, partition table `0xC000`, app `0x20000`
- **SHA-256:** `2cc69421236523a03c74956ad13fcd41c33d62faa415dbeb9c3aa69869234247`

Flash at **`0x0`** with `S1` set to **DOWN (ESP32-C5)**:

```bash
esptool --chip esp32c5 -p /dev/ttyACM0 -b 460800 write-flash 0x0 \
  firmware/ESP32-C5_ESP-Hosted_v2.13.1_merged_0x0.bin
```

The host firmware (`vendor/xiaozhi-esp32`) resolves `espressif/esp_hosted`
**2.13.1** from the stock `^2.12.11`. Keep the host and C5 on the same
**major.minor** line; the OSPTEK-specific `~2.12.9` pin was removed in
[`alexmi256/xiaozhi-esp32#4`](https://github.com/alexmi256/xiaozhi-esp32/pull/4).

The older vendor `ESP32-C5_ESP-Hosted_v2.12.9_merged_0x0.bin` remains in
`vendor/osptek-esp32p4c5/firmware/` for reference only. Do not pair it with a
2.13.x host.

## Xiaozhi P4 image

The P4 firmware is built from `vendor/xiaozhi-esp32` with
`python3 scripts/build.py osptek/esp32-p4c5-ai-assistant --name osptek-p4c5-onboard-audio`.
It is not stored in this repo; rebuild it from the pinned submodule commit.
