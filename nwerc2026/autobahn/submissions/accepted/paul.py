#!/usr/bin/env python3
from collections import defaultdict

n = int(input())
cars = defaultdict(list)
for _ in range(n):
  x, v = map(int, input().split())
  cars[v].append(x)

vs = sorted(cars.keys())
res = 0
for v, w in zip(vs, vs[1:]):
  x, y = max(cars[v]), min(cars[w])
  res = max(res, (x-y) / (w-v))
print(res)
