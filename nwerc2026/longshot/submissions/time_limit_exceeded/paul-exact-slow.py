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

vs = {0}
for u in s:
  vs |= {u+v for v in vs}
vs = sorted(vs)

step = {0: len(vs)}
def rec(lo, hi, klo, khi):
  if hi-lo == 1:
    step[klo] = lo
  else:
    md = (lo+hi) // 2
    kmd = blocks(vs[md])
    if klo > kmd:
      rec(lo, md, klo, kmd)
    if kmd > khi:
      rec(md, hi, kmd, khi)

rec(0, len(vs), n+1, 0)
vs.append(10**18)

res = Fraction(0)
for k, i in sorted(step.items(), reverse=True):
  v = min(Fraction(vs[i], 1), 2*d - Fraction(w-sum(s), k+1))
  res = max(res, min(1, v / (2*d)))
print(f'{(Decimal(res.numerator) / res.denominator):.25f}'.rstrip('0').rstrip('.'))
