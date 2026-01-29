#!/usr/bin/env python3
import argparse
import sys


def read_bytes(path: str) -> bytes:
    with open(path, "rb") as f:
        return f.read()


def hexdump(data: bytes, width: int) -> str:
    lines = []
    for i in range(0, len(data), width):
        chunk = data[i : i + width]
        hex_part = " ".join(f"0x{b:02x}" for b in chunk)
        lines.append(hex_part)
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Read a binary file and print its bytes in hex."
    )
    parser.add_argument("path", help="Path to the binary file")
    parser.add_argument(
        "-w",
        "--width",
        type=int,
        default=16,
        help="Number of bytes per line (default: 16)",
    )
    args = parser.parse_args()

    if args.width <= 0:
        print("width must be a positive integer", file=sys.stderr)
        return 1

    try:
        data = read_bytes(args.path)
    except OSError as exc:
        print(f"failed to read file: {exc}", file=sys.stderr)
        return 1

    if not data:
        return 0

    print(hexdump(data, args.width))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
