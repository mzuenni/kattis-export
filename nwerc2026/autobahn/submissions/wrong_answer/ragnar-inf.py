#!/usr/bin/env python3

n = int(input())
xv = sorted(
    [tuple(map(int, input().split())) for _ in range(n)], key=lambda x: (x[1], -x[0])
)

maxt = 0

for i in range(n - 1):
    x1, v1 = xv[i]
    x2, v2 = xv[i + 1]
    t = (x2 - x1) / (v1 - v2) if v1 != v2 else float("inf")
    maxt = max(maxt, t)

print(maxt)
