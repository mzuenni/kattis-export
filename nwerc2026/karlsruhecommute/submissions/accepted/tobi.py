n, m, k = map(int, input().split())
par = [-1] * (n+1)

def find(u):
    if par[u] < 0:
        return u
    par[u] = find(par[u])
    return par[u]

def union(u, v):
    u, v = find(u), find(v)
    if u == v:
        return
    if par[u] > par[v]:
        u, v = v, u
    par[u] += par[v]
    par[v] = u

for _ in range(m):
    s = list(map(int, input().split()))[1:]
    s = s[1:-1] + s[::-1]
    for i in range(len(s)):
        union(s[i], s[(i+k)%len(s)])

print("possible" if find(1) == find(n) else "impossible")
