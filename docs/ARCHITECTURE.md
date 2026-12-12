# Architecture

BootGuardian is a two-layer trust framework for ESP32.

```
 Power-on
    |
    v
+---------------------------------------------+
| Layer 1 - Boot-time authenticity (Phase 1)  |
| ESP32 ROM -> verifies bootloader signature  |
|   Secure Boot V2, RSA/ECDSA per chip support|
|   public-key digest in eFuse (one-time)     |
| bootloader -> verifies app image signature  |
| FAIL => boot halts, app_main never runs     |
+---------------------+-----------------------+
                      | verified firmware runs
                      v
+---------------------------------------------+
| Layer 2 - Runtime / lifecycle trust (Ph. 2) |
| app_main(): Boot Guardian scoring engine    |
|  1. reset-storm counter   (NVS count)   -40  |
|  2. boot-timing deviation (esp_timer)  -20  |
|  3. config integrity hash (NVS+ECDSA)  -30  |
|  4. debug-port policy     (eFuses)     -30  |
| score = 100 - deductions                    |
+---------------------+-----------------------+
                      v
   >=70  SHUDDHA   (green LED)  full access
   55-69 MISHRA    (both LEDs)  restricted
   <55   ASHUDDHA  (red LED)    halt / lock
```

## Trust-state naming (IKS framing)
| State | Meaning | Score | LEDs |
|---|---|---|---|
| Shuddha (pure) | healthy, no anomalies | >= 70 | Green |
| Mishra (mixed) | degraded, soft anomalies | 55-69 | Green + Red |
| Ashuddha (impure) | compromised, halt | < 55 | Red |

## Design decisions
- Layer 1 is ESP-IDF's native Secure Boot (V1 or V2 profile).
- `bg_score.c` holds the pure scoring rules; `boot_guardian.c` gathers the inputs.
- The policy is signed on the host; only the public key is in the firmware.
- Bad config and reset storms halt regardless of score.
