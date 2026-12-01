#!/usr/bin/env python3

n, k = map(int, input().split())
p = [None] + [int(x)-1 for x in input().split()]

sz = [1] * n
for i in range(n-1, 0, -1):
  sz[p[i]] += sz[i]

dp = [[float(sz[i])] * (k+1) for i in range(n)]
for i in range(n-1, 0, -1):
  for a in range(k+1):
    for b in range(a+1):
      dp[p[i]][a] = max(dp[p[i]][a], sz[p[i]] - sz[i] + (b+1) * dp[i][a-b])
print(dp[0][k])
