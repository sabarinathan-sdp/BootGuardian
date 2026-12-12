# BootGuardian – Hardware-Assisted Secure Boot & Lifecycle Trust Framework

> Two-layer trust framework for ESP32-class IoT devices: **boot-time firmware authenticity** (hardware-anchored Secure Boot V2) plus a **runtime behavioural trust score** that classifies the device as *Shuddha / Mishra / Ashuddha*.

![status](https://img.shields.io/badge/status-research%20prototype-orange)
![target](https://img.shields.io/badge/target-ESP32-blue)
![idf](https://img.shields.io/badge/ESP--IDF-v5.5.x-informational)
![license](https://img.shields.io/badge/license-MIT-green)

> **Prototype notice:** this is an educational/research implementation. Read [docs/KNOWN_ISSUES.md](docs/KNOWN_ISSUES.md) and [docs/THREAT_MODEL.md](docs/THREAT_MODEL.md) before relying on it for anything real.

## Why this exists
Secure Boot proves the firmware was signed. It cannot tell you whether the device is **behaving** normally *after* boot: tampered configuration, glitch/reset probing, open debug ports. BootGuardian adds a lightweight lifecycle layer on top of the hardware root of trust.

## Features
- **Layer 1 – Authenticity:** ESP-IDF Secure Boot V2, public-key digest in eFuse (one-time programmable), forged or bit-flipped images halt before `app_main()`.
- **Layer 2 – Boot Guardian:** additive scoring from four checks:

| Check | Source of truth | Weight |
|---|---|---|
| Reset storm | boot counter in NVS | 40 (20 soft) |
| Boot timing (needs calibration) | `esp_timer` | 20 |
| Config integrity | ECDSA-signed policy in NVS | 30 |
| Debug policy | JTAG / UART-download eFuses vs signed policy | 30 |

- **Trust states:** `>=70` Shuddha · `55-69` Mishra (restricted) · `<55` Ashuddha (halt). Bad config or 6 quick resets always halt.
- **Host tooling:** key generation, config signing/provisioning, firmware signature verification.
- **Visual feedback:** SSD1306 OLED + two LEDs.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Setup
Follow [docs/SETUP.md](docs/SETUP.md). Development mode writes no eFuses.

## Test cases
TC-01 … TC-07 (forged firmware, bit-flip, clean boot, config tamper, reset storm, JTAG open, combined anomalies) are defined in [docs/TEST_PLAN.md](docs/TEST_PLAN.md).
**Measured results are not published yet**; they'll be added under `docs/evidence/` once captured.

## Status
See [docs/KNOWN_ISSUES.md](docs/KNOWN_ISSUES.md). Not yet tested on hardware.

## Naming (IKS framing)
*Shuddha* (pure), *Mishra* (mixed), *Ashuddha* (impure) are used as trust-state labels.

## Contributing / Security
See [SECURITY.md](SECURITY.md). Never commit private keys.

## Authors & acknowledgements
- Sabarinathan M – B.E. Computer Science (Cyber Security), Sri Krishna College of Technology, Coimbatore
- Team: Asraf I, Noor Mohammed
- Faculty guide: Dr. Naveenbalaji G

## License
MIT – see [LICENSE](LICENSE).
