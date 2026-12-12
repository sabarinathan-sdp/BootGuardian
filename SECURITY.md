# Security Policy

BootGuardian is a **research / educational prototype**, not a production-certified product.
See [docs/KNOWN_ISSUES.md](docs/KNOWN_ISSUES.md) and [docs/THREAT_MODEL.md](docs/THREAT_MODEL.md) for known gaps.

## Reporting a vulnerability
Open a private GitHub Security Advisory on this repository (Security -> Advisories -> New draft).
Do not file public issues for exploitable findings. Include: affected file/commit, reproduction steps,
hardware revision (ESP32 chip revision matters), and impact.

## Key handling rules for contributors
- Never commit `*.pem`, eFuse key blobs or `sdkconfig` containing key paths. `.gitignore` blocks these; verify with `git status` before every push.
- If a private key is ever pushed, treat it as compromised: rotating a burned eFuse key digest is **not possible** on ESP32 once secure boot is enabled, so the device(s) are permanently bound to that key.
