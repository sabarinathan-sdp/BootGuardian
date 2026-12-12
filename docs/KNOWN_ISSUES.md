# Issue status

| # | Status |
|---|---|
| 1, 2, 5, 6, 7 | Fixed (compiles with ESP-IDF v5.5.1) |
| 3 | Partly: measured from `app_main` entry; check skipped until calibrated |
| 4, 18 | Fixed: boot counter in NVS, cleared after 10 s uptime |
| 8, 22 | Fixed: separate V1 / V2 Secure Boot profiles |
| 9 | Fixed as opt-in `sdkconfig.production` (build-tested only) |
| 10 | Fixed: config is ECDSA-signed (trustworthy only with Secure Boot on) |
| 11-13, 28-31 | Fixed: docs rewritten |
| 14, 15, 16, 17, 19, 20, 21 | Fixed |
| 23, 25, 26, 27, 32, 33 | Fixed |
| 24 | Partly: JTAG / UART policy enforced; `sensor_whitelist` and endpoint have no consumer |

## Still open
- An older validly signed config or firmware can be replayed (no anti-rollback).
- An attacker with flash write access can reset the boot counter.
- No fault-injection resistance, no tamper-evident log, NVS not encrypted.
- Nothing has been tested on real hardware.
