n, k = map(int, input().split())
p = [-1] + [int(x) - 1 for x in input().split()]

dp = [[0]*(k+1) for _ in range(n)]
s = [1]*n

for i in reversed(range(1, n)):
    s[p[i]] += s[i]
    for a in range(k+1):
        for b in range(a):
            dp[i][a] = max(dp[i][a], dp[i][a-b] + dp[i][b])
    for a in reversed(range(k+1)):
        for b in range(a):
            dp[i][a] = max(dp[i][a], (a-b) * (s[i] + dp[i][b]) + dp[i][b])
    for a in range(k+1):
        dp[p[i]][a] = max(dp[p[i]][a], dp[i][a])

print(n+dp[0][k])
