import binascii

P1 = b"This is a known message!"
C1 = bytes.fromhex("a469b1c502c1cab966965e50425438e1bb1b5f9037a4c159")
C2 = bytes.fromhex("bf73bcd3509299d566c35b5d450337e1bb175f903fafc159")

# OFB: P2 = P1 xor C1 xor C2
P2 = bytes([p ^ c1 ^ c2 for p, c1, c2 in zip(P1, C1, C2)])
print("P2 (ascii):", P2)
print("P2 (hex)  :", P2.hex())

