# This is just a (very slow) transcription of tobi.cpp
import heapq
import random
import sys

random.seed(0)
sys.setrecursionlimit(10**6)

n, m = map(int, input().split())
g = [[] for _ in range(n)]
gt = [[] for _ in range(n)]
for _ in range(m):
    u, v, w = map(int, input().split())
    u -= 1
    v -= 1
    g[u].append((v, w))
    gt[v].append((u, w))

def dijkstra(adj):
    dist = [(float('inf'), 0)] * n
    p = [None] * n
    dist[0] = (0, 0)
    pq = [(0, 0, 0)]
    while pq:
        d, e, u = heapq.heappop(pq)
        if (d, e) > dist[u]:
            continue
        for v, w in adj[u]:
            relax = (d + w, e - 1)
            if relax < dist[v]:
                dist[v] = relax
                heapq.heappush(pq, (*relax, v))
                p[v] = u
    return [d for d, _ in dist], p

d, p = dijkstra(g)
dr, pr = dijkstra(gt)

hash = [random.getrandbits(64) for _ in range(n)]
U = 0
for h in hash:
    U ^= h

path = [0] * n
for i in sorted(range(n), key=lambda i: d[i]):
    if p[i] is not None:
        path[i] = path[p[i]] ^ hash[i]
path = set(path)

tree = [[] for _ in range(n)]
for u in range(1, n):
    if pr[u] is not None:
        tree[pr[u]].append(u)

need = [0] * n
seen = [False] * n

ans = []

conflicts = 0
def dfs(u, h):
    global conflicts
    h ^= hash[u]
    seen[u] = True
    r = need[u]
    need[u] = 0
    conflicts -= r
    for v, w in g[u]:
        if dr[u] + d[v] > w and not seen[v]:
            need[v] += 1
            conflicts += 1
    if conflicts == 0 and h ^ U in path:
        ans.append(u)
    for v in tree[u]:
        dfs(v, h)
    for v, w in g[u]:
        if dr[u] + d[v] > w and not seen[v]:
            need[v] -= 1
            conflicts -= 1
    conflicts += r
    need[u] = r
    seen[u] = False

dfs(0, 0)

print(len(ans))
print(*(x + 1 for x in ans))
