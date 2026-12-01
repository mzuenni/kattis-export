#!/usr/bin/env python3
x = input()
d = 0
if x[0] == "A":
    d = 1
if x[0] == "B":
    d = 2
if d > 0:
    s = input()
    for i in [1, 2]:
        print("".join(chr(ord("a") + (ord(c) - ord("a") + i * d) % 26) for c in s))
else:
    s, t = input().split()
    d = (ord(t[0]) - ord(s[0])) % 26
    if d in [1, 25]:
        print("Anna")
    elif d in [2, 24]:
        print("Ben")
    else:
        assert False
    if d in [24, 25]:
        s, t = t, s
        d = 26 - d
    print("".join(chr(ord("a") + (ord(c) - ord("a") - d) % 26) for c in s))
