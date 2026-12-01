#!/usr/bin/env python3
import math
import sys

sys.setrecursionlimit(1000000)

# This was supposed to an incorrect solution, but it seems to work...
# Stresstesting didn't find any counterexamples

n, m, k = map(int, input().split())

uf = [i for i in range(n)]


def q(x):
    if uf[x] != x:
        uf[x] = q(uf[x])
    return uf[x]


for _ in range(m):
    stops = list(map(lambda x: int(x) - 1, input().split()[1:]))
    ss = stops + stops[-2:0:-1]
    for i in range(len(stops)):
        g = math.gcd(len(ss), k)
        if i+g < len(ss):
            u = ss[i]
            v = ss[i + g]
            uf[q(u)] = uf[q(v)] = min(q(u), q(v))
if q(0) == q(n - 1):
    print("possible")
else:
    print("impossible")
