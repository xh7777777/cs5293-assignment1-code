#!/usr/bin/env python3
from pathlib import Path
import sys


FILES = ["cbc.enc", "cfb.enc", "ecb.enc", "ofb.enc"]
BYTE_INDEX = 54  # 55th byte (0-based)


def parse_bit_index(argv):
    if len(argv) < 2:
        return 0
    try:
        bit = int(argv[1])
    except ValueError:
        raise SystemExit("bit index must be an integer 0-7")
    if bit < 0 or bit > 7:
        raise SystemExit("bit index must be in [0, 7]")
    return bit


def main():
    bit_index = parse_bit_index(sys.argv)
    mask = 1 << bit_index

    for name in FILES:
        path = Path(name)
        data = bytearray(path.read_bytes())
        if len(data) <= BYTE_INDEX:
            raise SystemExit(f"{name} is too short (<55 bytes)")

        data[BYTE_INDEX] ^= mask
        out_path = path.with_name(f"{path.stem}_cor{path.suffix}")
        out_path.write_bytes(data)

    print(f"Done. Flipped bit {bit_index} in byte 55 for {len(FILES)} files.")


if __name__ == "__main__":
    main()
