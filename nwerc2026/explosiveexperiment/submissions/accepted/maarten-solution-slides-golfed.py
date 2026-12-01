#!/usr/bin/env python3

c, d, x, p = map(int, input().split())
d1 = d // 2 if c == 0 else min(d, ((x := -(-x // p)) - (mod := 2 * x == c + 2 * d and x % 2 == 0)) // 2)
print((c1 := 0 if c == 0 else max(1 + mod, x - 2 * d1)), d1, c - c1, d - d1)
