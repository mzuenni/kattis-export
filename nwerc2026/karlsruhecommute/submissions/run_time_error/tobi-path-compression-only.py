n, m, k = map(int, input().split())
par = list(range(n+1))

def find(u):
    if par[u] != u:
        par[u] = find(par[u])
    return par[u]

# should receive "RecursionError: maximum recursion depth exceeded"
def union(u, v):
    par[find(u)] = find(v)

for _ in range(m):
    s = list(map(int, input().split()))[1:]
    s = s[1:-1] + s[::-1]
    for i in range(len(s)):
        union(s[i], s[(i+k)%len(s)])

print("possible" if find(1) == find(n) else "impossible")
