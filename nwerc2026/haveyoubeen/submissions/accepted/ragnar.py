#!/usr/bin/env python3

x = "NWERC"
h = {c: i for (i, c) in enumerate(x)}
s = [h[x] for x in input().strip()]
print(1 + sum(0 if s[i] + 1 == s[i + 1] else 1 for i in range(len(s) - 1)))
