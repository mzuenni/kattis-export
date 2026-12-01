#!/usr/bin/env python3
import math
import random

random.seed(123)

def solve(digits):
  if len(digits) == 1:
    d = digits[0]
    return d if d in [2, 3, 5, 7] else 11 if d == 1 else None
  if math.gcd(*digits) > 1 or set(digits) <= {0, 2, 4, 5, 6, 8}:
    return None
  while True:
    k = random.randrange(5)
    ds = digits + [random.choice(digits) for _ in range(k)]
    n = int(''.join(map(str, random.sample(ds, len(ds)))))
    if len(str(n)) != len(ds):
      continue
    if all(n%k != 0 for k in range(2, 1+math.isqrt(n))):
      return n

input()
res = solve(list(map(int, input().split())))
print(str(res) if res is not None else 'impossible')
