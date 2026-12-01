n, k = map(int, input().split())
p = [-1] + [int(x) - 1 for x in input().split()]

dp = [[0.0]*(k+1) for _ in range(n)]
s = [1]*n

for i in reversed(range(1, n)):
    s[p[i]] += s[i]
    for a in reversed(range(k+1)):
        for b in range(a):
            dp[p[i]][a] = max(dp[p[i]][a], (a-b) * (s[i] + dp[i][b]) + dp[i][b])

print(n+dp[0][k])
