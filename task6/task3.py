from binascii import unhexlify, hexlify

p_yes = b"Yes" + bytes([0x0d])*13
print("p1_yes_hex =", p_yes.hex())

p_no = b"No" + bytes([0x0e])*14
print("p1_no_hex  =", p_no.hex())

IV1 = unhexlify("31323334353637383930313233343536")
IV2 = unhexlify("31323334353637383930313233343537")

def xor(a,b): return bytes(x^y for x,y in zip(a,b))

P1_yes = unhexlify(p_yes.hex())
P1_no  = unhexlify(p_no.hex())

P2_yes = xor(xor(P1_yes, IV1), IV2)
P2_no  = xor(xor(P1_no,  IV1), IV2)

print("P2_yes_hex =", P2_yes.hex())
print("P2_no_hex  =", P2_no.hex())

with open("p2_yes.bin", "wb") as f:
    f.write(P2_yes)

with open("p2_no.bin", "wb") as f:
    f.write(P2_no)
