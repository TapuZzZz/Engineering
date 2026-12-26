import numpy as np
from pathlib import Path


def main():
    print("Select mode:")
    print("1: Encode")
    print("2: Decode")

    while(True):
        mode = input()

        if (mode == "1"):
            encoder()
            break

        elif (mode == "2"):
            decoder()
            break

        else:
            print("Input Error")


def encoder():
    print("[!] running encoder")

    BASE_DIR = Path(__file__).resolve().parent
    img_path = BASE_DIR / "Nature.bmp"

    with open(img_path, "rb") as f:
        raw_bytes = bytearray(f.read())

    pixel_offset = int.from_bytes(raw_bytes[10:14], byteorder="little")

    message = input("[*] Enter your secret: ")
    message_bytes = np.frombuffer(message.encode("utf-8"), dtype=np.uint8)
    message_bits = np.unpackbits(message_bytes)
    msg_len = len(message_bits)

    if msg_len > len(raw_bytes) - pixel_offset:
        print("[!] Error: Message is too long for this image!")
        return

    raw_bytes[6:10] = msg_len.to_bytes(4, byteorder="little")

    for i, bit in enumerate(message_bits):
        raw_bytes[pixel_offset + i] = (raw_bytes[pixel_offset + i] & 0xFE ) | int(bit)

    output_path = BASE_DIR / "Nature-SECRET.bmp"
    with open(output_path, "wb") as f:
        f.write(raw_bytes)


def decoder():
    print("[!] running decoder")

    BASE_DIR = Path(__file__).resolve().parent
    secret_img_path = BASE_DIR / "Nature-SECRET.bmp"

    with open(secret_img_path, "rb") as f:
        raw_bytes = f.read()

    pixel_offset = int.from_bytes(raw_bytes[10:14], byteorder="little")
    msg_len = int.from_bytes(raw_bytes[6:10], byteorder="little")

    pixels = np.frombuffer(raw_bytes, dtype=np.uint8, offset=pixel_offset, count=msg_len)
    extracted_bits = pixels & 1

    extracted_bytes = np.packbits(extracted_bits)
    message = extracted_bytes.tobytes().decode("utf-8")

    print(f"[+] Secret message: {message}")

if __name__ == "__main__":
    main()