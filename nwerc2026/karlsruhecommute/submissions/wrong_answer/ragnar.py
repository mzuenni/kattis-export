#!/usr/bin/env python3
import sys

sys.setrecursionlimit(1000000)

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
        # WRONG ANSWER
        # because this doesn't update all required nodes
        # In particular, if u=11, v=21, q(u)=10, q(v)=20,
        # then linking v to 10 does not 20 to 10.
        uf[u] = uf[v] = min(q(u), q(v))
if q(0) == q(n - 1):
    print("possible")
else:
    print("impossible")
