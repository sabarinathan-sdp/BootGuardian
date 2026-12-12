"""Print firmware digests and verify the signature that 'idf.py build' applied."""
import argparse
import hashlib
import subprocess
import sys


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("firmware", nargs="?", default="build/secure_boot_demo.bin")
    ap.add_argument("--version", choices=["1", "2"], default="2", help="Secure Boot version")
    ap.add_argument("--key", default="secure_boot_signing_key.pem")
    args = ap.parse_args()

    with open(args.firmware, "rb") as f:
        data = f.read()
    print(f"File    : {args.firmware} ({len(data):,} bytes)")
    print(f"SHA-256 : {hashlib.sha256(data).hexdigest()}")
    print(f"BLAKE2s : {hashlib.blake2s(data).hexdigest()}  (report only, not verified by the device)")

    # Exit status is espsecure's: non-zero when verification fails.
    sys.exit(subprocess.run(["espsecure.py", "verify_signature", "--version", args.version,
                             "--keyfile", args.key, args.firmware]).returncode)


if __name__ == "__main__":
    main()
