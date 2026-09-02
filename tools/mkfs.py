import struct
import sys

MAGIC = 0x48345831
BLOCK = 1024

def main(path: str) -> None:
    image = bytearray(BLOCK * 32)
    struct.pack_into("<IIII", image, 0, MAGIC, BLOCK, 32, 1)
    payload = b"H4X filesystem image\n"
    image[BLOCK:BLOCK + len(payload)] = payload
    with open(path, "wb") as f:
        f.write(image)

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: mkfs.py OUTPUT")
    main(sys.argv[1])
