#!/usr/bin/env python3

n, w, d = map(int, input().split())
s = list(map(int, input().split()))

def check(v):
  dp = [(1, 0) for _ in range(1 << n)]
  for x in range(1 << n):
    k, t = dp[x]
    for i in range(n):
      if not (x & (1 << i)):
        y = x | (1 << i)
        dp[y] = max(dp[y], (k+1, 0) if t+s[i] >= v else (k, t+s[i]))
  return sum(s) + dp[-1][0] * (2*d-v) >= w

lo, hi = 0, 1
for _ in range(27):
  md = 0.5 * (lo+hi)
  lo, hi = (md, hi) if check(md * 2*d) else (lo, md)
print(lo)
