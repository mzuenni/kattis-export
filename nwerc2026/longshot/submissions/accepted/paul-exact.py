#!/usr/bin/env python3
from decimal import Decimal
from fractions import Fraction

n, w, d = map(int, input().split())
s = list(map(int, input().split()))

def blocks(v):
  dp = [(0, 0) for _ in range(1 << n)]
  for x in range(1 << n):
    k, t = dp[x]
    for i in range(n):
      if not (x & (1 << i)):
        y = x | (1 << i)
        dp[y] = max(dp[y], (k+1, 0) if t+s[i] >= v else (k, t+s[i]))
  return dp[-1][0]

if sum(s) + (n+1)*(2*d) <= w:
  print(0)
elif sum(s) >= w:
  print(1)
else:
  vs = {0}
  for u in s:
    vs |= {u+v for v in vs}
  vs = sorted([v for v in vs if v < 2*d]) + [2*d]

  lo, hi = 0, len(vs)-1
  while hi-lo > 1:
    md = (lo+hi) // 2
    k = blocks(vs[md])
    lo, hi = (md, hi) if sum(s) + (k+1)*(2*d-vs[md]) >= w else (lo, md)
  k = blocks(vs[hi])
  v = 2*d - Fraction(w-sum(s), k+1)
  res = max(vs[lo], v) / Fraction(2*d)
  print(f'{(Decimal(res.numerator) / res.denominator):.25f}'.rstrip('0').rstrip('.'))
