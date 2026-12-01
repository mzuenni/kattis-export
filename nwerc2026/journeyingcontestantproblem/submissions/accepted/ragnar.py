#!/usr/bin/env python3

import heapq
import sys

sys.setrecursionlimit(10**6)

n, m = map(int, input().split())

adj = [[] for _ in range(n)]
adjr = [[] for _ in range(n)]
for _ in range(m):
    u, v, w = map(int, input().split())
    u -= 1
    v -= 1
    adj[u].append((v, w))
    adjr[v].append((u, w))

s = 0

wanted_hash = 0
for u in range(1, n):
    wanted_hash ^= hash(str(u))


# Dijkstra from s to all other nodes
from_s = [10**18] * n
from_s[s] = 0
fwd_children = [[] for _ in range(n)]
fwd_hashes = [0] * n

pq = [(0, s)]
while pq:
    d, u = heapq.heappop(pq)
    if d > from_s[u]:
        continue

    if u != s:
        # If there is a unique shortest tight edge leading to v, that's the parent.
        best = (10**18, -1)
        cnt = 0
        # print(f"Find parent of {u} at dist {d}")
        for v, w in adjr[u]:
            # print(
            # f"checking {v} -> {u} with weight {w}, from_s[{v}] = {from_s[v]}, d = {d}"
            # )
            if from_s[v] + w == d:
                if w == best[0]:
                    cnt += 1
                else:
                    best = min(best, (w, v))
                    cnt = 1
        assert cnt > 0
        if cnt == 1:
            parent = best[1]
            fwd_children[parent].append(u)
        if cnt > 1:
            # We can't use u after s
            continue

    if u != s:
        # print(f"hash {u} = hash {parent} ^ {u}")
        fwd_hashes[u] = fwd_hashes[parent] ^ hash(str(u))
    for v, w in adj[u]:
        if d + w < from_s[v]:
            # print(f"push {v} from {u}")
            heapq.heappush(pq, (d + w, v))
            from_s[v] = d + w

fwd_hashes = set(fwd_hashes)

# Dijkstra to s from all other nodes
to_s = [10**18] * n
to_s[s] = 0
rev_children = [[] for _ in range(n)]

pq = [(0, s)]
while pq:
    d, u = heapq.heappop(pq)
    if d > to_s[u]:
        continue

    if u != s:
        # If there is a unique shortest tight edge leading to v, that's the parent.
        best = (10**18, -1)
        cnt = 0
        for v, w in adj[u]:
            if to_s[v] + w == d:
                if w == best[0]:
                    cnt += 1
                else:
                    best = min(best, (w, v))
                    cnt = 1
        assert cnt > 0
        if cnt == 1:
            parent = best[1]
            rev_children[parent].append(u)
        if cnt > 1:
            # We can't use u after s
            continue
        # print(f"Find parent of {u} at dist {d}, parent = {parent}")

    for v, w in adjr[u]:
        if d + w < to_s[v]:
            heapq.heappush(pq, (d + w, v))
            to_s[v] = d + w

# Do a DFS on rev_children.

ans = []
required = {}
missing = set()
path = set()
h = 0
u = 0

# print("fwd", fwd_hashes)


def dfs(u):
    global h
    needed = []
    for v, w in adj[u]:
        if w < to_s[u] + from_s[v]:
            needed.append(v)
    for x in needed:
        if x not in required:
            required[x] = 1
        else:
            required[x] += 1
        if x not in path:
            missing.add(x)
    was_missing = False
    if u in missing:
        was_missing = True
        missing.remove(u)

    # print(u, h, wanted_hash ^ h)
    if not missing and (wanted_hash ^ h) in fwd_hashes:
        ans.append(u)

    for v in rev_children[u]:
        path.add(v)
        h ^= hash(str(v))
        dfs(v)
        h ^= hash(str(v))
        path.remove(v)
    if was_missing:
        missing.add(u)
    for x in needed:
        if required[x] == 1:
            del required[x]
            if x in missing:
                missing.remove(x)
        else:
            required[x] -= 1


dfs(0)

print(len(ans))
print(*(x + 1 for x in ans))
