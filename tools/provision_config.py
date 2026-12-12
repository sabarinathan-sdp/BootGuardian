"""Sign config/device_config.json and build the NVS image that carries it."""
import csv
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CONFIG = os.path.join(ROOT, "config", "device_config.json")
KEY = os.path.join(ROOT, "config_signing_key.pem")
OUT = os.path.join(ROOT, "build_nvs")


def nvs_partition():
    """Return (offset, size) of the nvs partition from partitions.csv."""
    with open(os.path.join(ROOT, "partitions.csv"), newline="") as f:
        for row in csv.reader(f):
            if row and row[0].strip() == "nvs":
                return row[3].strip(), row[4].strip()
    sys.exit("[ERROR] no nvs partition in partitions.csv")


def main():
    for path in (CONFIG, KEY):
        if not os.path.exists(path):
            sys.exit(f"[ERROR] {path} not found")
    with open(CONFIG, "rb") as f:
        raw = f.read()
    json.loads(raw)  # reject malformed policy before signing it
    if len(raw) > 4000:
        sys.exit("[ERROR] config larger than 4000 bytes")

    os.makedirs(OUT, exist_ok=True)
    sig = os.path.join(OUT, "config.sig")
    subprocess.run(["openssl", "dgst", "-sha256", "-sign", KEY, "-out", sig, CONFIG], check=True)

    table = os.path.join(OUT, "nvs_data.csv")
    with open(table, "w", newline="") as f:
        w = csv.writer(f)
        w.writerows([["key", "type", "encoding", "value"],
                     ["bgcfg", "namespace", "", ""],
                     ["policy", "file", "binary", CONFIG],
                     ["sig", "file", "binary", sig]])

    offset, size = nvs_partition()
    image = os.path.join(OUT, "nvs.bin")
    subprocess.run([sys.executable, "-m", "esp_idf_nvs_partition_gen", "generate",
                    table, image, size], check=True)
    print(f"\n[OK] Flash with:\n  esptool.py --port <PORT> write_flash {offset} {image}")


if __name__ == "__main__":
    main()
