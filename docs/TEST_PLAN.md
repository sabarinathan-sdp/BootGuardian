# Test plan

| ID | Scenario | Board | Expected |
|---|---|---|---|
| TC-01 | Flash an app built with `CONFIG_SECURE_BOOT_BUILD_SIGNED_BINARIES=n` (unsigned) at 0x20000 | Secure Boot | Bootloader rejects it |
| TC-02 | Flip one byte of the signed app image and flash it at 0x20000 | Secure Boot | Bootloader rejects it |
| TC-03 | Clean provisioned boot | Secure Boot | 100 SHUDDHA |
| TC-04 | Change the config without re-signing | Any | CONFIG:FAIL, halt |
| TC-05 | 6 resets, each within 10 s | Any | RESET:FAIL(6), halt |
| TC-06 | Clean boot, JTAG open | Development | 70 SHUDDHA (boundary) |
| TC-07 | 3-5 quick resets, JTAG open | Development | 50 ASHUDDHA |

`gcc -Imain tests/test_score.c main/bg_score.c -o t && ./t` checks the scoring rules on a PC.

Emulator results (QEMU, development build, not hardware): unprovisioned and tampered config halt;
clean boot 70; third quick boot 50; sixth 30. **No hardware results are recorded yet.**
