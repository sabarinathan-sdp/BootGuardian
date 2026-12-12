"""Generate the Secure Boot signing key and the config signing key (once, offline)."""
import argparse
import os
import subprocess
import sys

BOOT_KEY = "secure_boot_signing_key.pem"
CFG_KEY = "config_signing_key.pem"
CFG_PUB = os.path.join("main", "config_public_key.pem")


def openssl(*args):
    subprocess.run(["openssl", *args], check=True)


def ecdsa_key(path):
    openssl("ecparam", "-name", "prime256v1", "-genkey", "-noout", "-out", path)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--secure-boot", choices=["v1", "v2"], required=True,
                    help="v2: chip rev >= 3.0 (RSA-3072); v1: older chips (ECDSA P-256)")
    args = ap.parse_args()

    for path in (BOOT_KEY, CFG_KEY, CFG_PUB):
        if os.path.exists(path):
            sys.exit(f"[ERROR] {path} exists. Refusing to overwrite: a burned key cannot be replaced.")

    os.umask(0o077)  # private keys readable by owner only (POSIX)
    if args.secure_boot == "v2":
        openssl("genrsa", "-out", BOOT_KEY, "3072")
    else:
        ecdsa_key(BOOT_KEY)
    ecdsa_key(CFG_KEY)
    openssl("ec", "-in", CFG_KEY, "-pubout", "-out", CFG_PUB)

    print(f"[OK] {BOOT_KEY} and {CFG_KEY} created. Back them up offline; never commit them.")
    print(f"[OK] {CFG_PUB} is embedded into the firmware at build time.")


if __name__ == "__main__":
    main()
