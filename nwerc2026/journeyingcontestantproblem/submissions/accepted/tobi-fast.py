# tobi.py with PyPy slowdowns removed:
# - read lines with sys.stdin.readline instead of the slower input()
# - 62-bit hashes, so PyPy keeps them as machine words instead of bigints
# - Dijkstra keeps distances and edge counts in separate lists instead of tuples
# - DFS via pajenegod's bootstrap instead of native recursion, which is slow
#   in PyPy at depth 2*10^5 and may overflow the stack. Source:
#   https://github.com/cheran-senthil/PyRival/blob/master/pyrival/misc/bootstrap.py
#   (recursive calls become `yield f(...)`, and the function ends with `yield`)
import heapq
import random
import sys
from types import GeneratorType


def bootstrap(f, stack=[]):
    def wrappedfunc(*args, **kwargs):
        if stack:
            return f(*args, **kwargs)
        to = f(*args, **kwargs)
        while True:
            if type(to) is GeneratorType:
                stack.append(to)
                to = next(to)
            else:
                stack.pop()
                if not stack:
                    break
                to = stack[-1].send(to)
        return to

    return wrappedfunc


random.seed(0)

input = sys.stdin.readline

n, m = map(int, input().split())
g = [[] for _ in range(n)]
gt = [[] for _ in range(n)]
for _ in range(m):
    u, v, w = map(int, input().split())
    u -= 1
    v -= 1
    g[u].append((v, w))
    gt[v].append((u, w))

INF = 10**18

def dijkstra(adj):
    dist = [INF] * n
    edges = [0] * n
    p = [None] * n
    dist[0] = 0
    pq = [(0, 0, 0)]
    while pq:
        du, e, u = heapq.heappop(pq)
        if du > dist[u] or (du == dist[u] and e > edges[u]):
            continue
        for v, w in adj[u]:
            nd = du + w
            if nd < dist[v] or (nd == dist[v] and e - 1 < edges[v]):
                dist[v] = nd
                edges[v] = e - 1
                heapq.heappush(pq, (nd, e - 1, v))
                p[v] = u
    return dist, p

d, p = dijkstra(g)
dr, pr = dijkstra(gt)

hash = [random.getrandbits(62) for _ in range(n)]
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
@bootstrap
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
        yield dfs(v, h)
    for v, w in g[u]:
        if dr[u] + d[v] > w and not seen[v]:
            need[v] -= 1
            conflicts -= 1
    conflicts += r
    need[u] = r
    seen[u] = False
    yield

dfs(0, 0)

print(len(ans))
print(*(x + 1 for x in ans))
