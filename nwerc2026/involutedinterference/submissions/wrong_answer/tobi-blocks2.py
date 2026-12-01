# We can probably save the 8 length bits by using C++ and brute-forcing the length.

import hashlib
import random

random.seed(0)

HASH_BITS = 20
SALT = "something something"

def h(m, name):
    return ''.join(f'{byte:08b}' for byte in hashlib.sha256((SALT+name+m).encode()).digest())[:HASH_BITS]

name = input()
s = input()
if name == "Alice":
    alice = f"{len(s):08b}{h(s, name)}{s}{'0'*1013}"[:1013]
    o = random.randrange(len(alice))
    print(alice[o:] + alice[:o])
if name == "Bob":
    bob = f"{len(s):08b}{h(s, name)}{s}"
    print(f"{bob}{'0'*(506-len(bob))}{bob}{'0'*2026}"[:2026])
if name == "Carol":
    s = s+s
    ans = {"Alice": "", "Bob": ""}
    for i in range(len(s)//2):
        l = int(s[i:i+8], 2)
        for sender in ["Alice", "Bob"]:
            if h(s[i+8+HASH_BITS:i+8+HASH_BITS+l], sender) == s[i+8:i+8+HASH_BITS]:
                ans[sender] = s[i+8+HASH_BITS:i+l+8+HASH_BITS]
    print(ans["Alice"])
    print(ans["Bob"])
