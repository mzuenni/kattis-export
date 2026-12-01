#!/usr/bin/env python3

import heapq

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

# Dijkstra from s to all other nodes
from_s = [10**18] * n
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

    from_s[u] = d
    if u != s:
        # print(f"hash {u} = hash {parent} ^ {u}")
        fwd_hashes[u] = fwd_hashes[parent] ^ hash(str(u))
    for v, w in adj[u]:
        if d + w < from_s[v]:
            # print(f"push {v} from {u}")
            heapq.heappush(pq, (d + w, v))
            from_s[v] = d + w

# Dijkstra to s from all other nodes
to_s = [10**18] * n
rev_children = [[] for _ in range(n)]
rev_hashes = [0] * n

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

    to_s[u] = d
    if u != s:
        # print(f"hash {u} = hash {parent} ^ {u}")
        rev_hashes[u] = rev_hashes[parent] ^ hash(str(u))
    for v, w in adjr[u]:
        if d + w < to_s[v]:
            heapq.heappush(pq, (d + w, v))
            to_s[v] = d + w
# print("children", fwd_children)
# print("rev_children", rev_children)
# print("fwd_hashes", fwd_hashes)
# print("rev_hashes", rev_hashes)

fwd_hashes = set(fwd_hashes)
# rev_hashes = set(rev_hashes)

wanted_hash = 0
for u in range(1, n):
    wanted_hash ^= hash(str(u))

ans = []
for u in range(0, n):
    if wanted_hash ^ rev_hashes[u] in fwd_hashes:
        ans.append(u)

print(len(ans))
print(*(x + 1 for x in ans))
