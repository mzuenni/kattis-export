#!/usr/bin/env python3

n, k = map(int, input().split())
p = [None] + [int(x)-1 for x in input().split()]

sz = [1] * n
for i in range(n-1, 0, -1):
  sz[p[i]] += sz[i]

dp = [float(sz[i]) for i in range(n) for _ in range(k+1)]
for i in range(n-1, 0, -1):
  for a in range(k+1):
    for b in range(a+1):
      dp[p[i]*(k+1) + a] = max(dp[p[i]*(k+1) + a], sz[p[i]] - sz[i] + (b+1) * dp[i*(k+1) + a-b])
print(dp[k])
