import sys
sys.setrecursionlimit(10**6)

n, m, k = map(int, input().split())
g = [[] for _ in range(n+1)]

for _ in range(m):
    s = list(map(int, input().split()))[1:]
    s = s[1:-1] + s[::-1]
    for i in range(len(s)):
        u, v = s[i], s[(i+k)%len(s)]
        g[u].append(v)
        g[v].append(u)

seen = set()
def dfs(u):
    if u in seen:
        return
    seen.add(u)
    for v in g[u]:
        dfs(v)

dfs(1)
print("possible" if n in seen else "impossible")
