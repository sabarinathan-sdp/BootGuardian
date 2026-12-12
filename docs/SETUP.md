# Setup (ESP-IDF v5.5.x, ESP32)

Run everything in an ESP-IDF terminal from the project root. OpenSSL must be on PATH.

## 1. Keys (once)
```bash
esptool.py --port <PORT> chip_id          # note the chip revision
python key_generate.py --secure-boot v2   # revision >= v3.0; use v1 for older chips
```
Needed even for development: the config public key is embedded at build time.

## 2. Development (no eFuse writes) — start here
```bash
idf.py set-target esp32
idf.py -p <PORT> flash
python tools/provision_config.py
esptool.py --port <PORT> write_flash 0x11000 build_nvs/nvs.bin
idf.py -p <PORT> monitor
```
Expected on a fresh dev board: `SCORE:70 SHUDDHA` (`POLICY:FAIL` because JTAG is open).
Before provisioning: `SCORE:40 ASHUDDHA`, halted.

## 3. Secure Boot — IRREVERSIBLE, spare board only
Delete `sdkconfig` and `build/`, then (use `..._v1` for old chips):
```bash
idf.py -D SDKCONFIG_DEFAULTS="sdkconfig.defaults;sdkconfig.secureboot_v2" bootloader
# run the esptool command the build prints: idf.py flash does NOT flash the bootloader
idf.py -p <PORT> flash
esptool.py --port <PORT> write_flash 0x11000 build_nvs/nvs.bin
```
The first boot burns the eFuses, including JTAG disable. Confirm the OLED shows `SECURE BOOT: ON`.

## 4. Production — IRREVERSIBLE and final
Add `;sdkconfig.production` (V2 only): flash encryption (release) and ROM download mode off.
Flash bootloader, app **and** the NVS image before the first boot; serial flashing is impossible
afterwards and this project has no OTA.

## Wiring
| ESP32 | Connect to |
|---|---|
| 3V3 / GND | OLED VCC / GND |
| GPIO21 / GPIO22 | OLED SDA / SCL |
| GPIO26 | 220 Ω → green LED → GND |
| GPIO27 | 220 Ω → red LED → GND |

## Timing calibration (optional)
Record `checkpoint +N us` over ~20 clean boots, then set `BG_BASELINE_US` and `BG_MARGIN_US`
in `main/boot_guardian.h`. Until then the timing check is skipped.
