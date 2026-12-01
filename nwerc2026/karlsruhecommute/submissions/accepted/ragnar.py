#!/usr/bin/env python3

import sys

sys.setrecursionlimit(10**9)

n, m, k = map(int, input().split())

uf = [i for i in range(n)]


def q(x):
    if uf[x] != x:
        uf[x] = q(uf[x])
    return uf[x]


for _ in range(m):
    stops = list(map(lambda x: int(x) - 1, input().split()[1:]))
    ss = stops + stops[-2:0:-1]
    for i in range(len(ss)):
        u = ss[i]
        v = ss[(i + k) % len(ss)]
        qu = q(u)
        qv = q(v)
        uf[u] = uf[v] = min(qu, qv)
        uf[max(qu, qv)] = min(qu, qv)
if q(0) == q(n - 1):
    print("possible")
else:
    print("impossible")
