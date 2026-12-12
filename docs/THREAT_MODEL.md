# Threat Model (prototype scope)

## Assets
Firmware authenticity, device policy/config integrity, signing private key, device debug interfaces.

## Attackers considered
| Attacker | Capability |
|---|---|
| A1 Remote/OTA | Pushes modified firmware or config over network |
| A2 Physical, UART | Has USB/UART access, can run `esptool.py` (flash read/write) |
| A3 Physical, debug | Can attach JTAG if left enabled |
| A4 Supply-chain / insider | Holds or steals the signing key, or ships pre-provisioned devices |

## Coverage matrix
| Threat | Mitigation | Status |
|---|---|---|
| Unsigned / bit-flipped app image | Secure Boot V2 (ROM + bootloader) | Delivered by ESP-IDF; TC-01/02 |
| Config tampering via flash write | ECDSA-signed policy | Mitigated with Secure Boot on; replay still possible |
| Repeated crash/glitch/reset probing | NVS boot counter | Attacker with flash write access can reset it |
| Debug port left open | JTAG eFuse check | Detect only; no burn automation |
| Fault injection / voltage glitch | Timing check (weak proxy) | **Not mitigated** |
| Bootloader replacement before secure boot is enabled | None | **Open** - secure boot must be burned first |
| Rollback to older signed firmware | None in this repo | **Open** - no anti-rollback counter implemented here |
| Signing key theft | Host-side key hygiene only | **Open** - no HSM / offline signing flow |
| UART ROM download mode abuse | `sdkconfig.production` | Open in development |
| Flash readout | `sdkconfig.production` | Open in development |

## Detection notes
- Wiping NVS removes the policy, which halts the device.
- There is no persistent tamper-evident boot log yet.
