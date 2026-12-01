import sys
import heapq


def dijkstra(graph, start):
    inf = 10**30
    dist = [inf] * len(graph)
    dist[start] = 0
    heap = [(0, start)]
    while heap:
        d, u = heapq.heappop(heap)
        if d != dist[u]:
            continue
        for v, w in graph[u]:
            nd = d + w
            if nd < dist[v]:
                dist[v] = nd
                heapq.heappush(heap, (nd, v))
    return dist


def chain_tree(graph, dist):
    """Build a tentative longest-path tree, then validate by Euler intervals."""
    n = len(graph)
    order = sorted(range(1, n), key=dist.__getitem__)
    depth = [0] * n
    parent = [0] * n
    children = [[] for _ in range(n)]
    tight = [[] for _ in range(n)]
    for u in order:
        deps = tight[u]
        best = 0
        for v, w in graph[u]:
            if dist[u] == w + dist[v]:
                deps.append(v)
                if depth[v] > depth[best]:
                    best = v
        parent[u] = best
        depth[u] = depth[best] + 1
        children[best].append(u)
    tin = [0] * n
    tout = [0] * n
    timer = 0
    stack = [0]
    while stack:
        u = stack.pop()
        if u < 0:
            tout[~u] = timer
        else:
            tin[u] = timer
            timer += 1
            stack.append(~u)
            stack.extend(children[u])
    for u in order:
        point = tin[parent[u]]
        for v in tight[u]:
            if depth[v] < 0 or not tin[v] <= point < tout[v]:
                depth[u] = -1
                break
    for u in range(n):
        children[u] = [v for v in children[u] if depth[v] >= 0]
    return children, depth


def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, m = data[:2]
    graph = [[] for _ in range(n)]
    reverse = [[] for _ in range(n)]
    for i in range(2, len(data), 3):
        u, v, w = data[i] - 1, data[i + 1] - 1, data[i + 2]
        graph[u].append((v, w))
        reverse[v].append((u, w))
    del data
    to_root = dijkstra(reverse, 0)
    from_root = dijkstra(graph, 0)
    prefix_tree, prefix_depth = chain_tree(graph, to_root)
    suffix_tree, suffix_depth = chain_tree(reverse, from_root)

    # A vertex before the pivot forces all tight successors before it too.
    # Thus the two halves of a valid route are paths in these chain trees.
    tin = [-1] * n
    tout = [-1] * n
    timer = 0
    stack = [0]
    while stack:
        u = stack.pop()
        if u < 0:
            tout[~u] = timer
        else:
            tin[u] = timer
            timer += 1
            stack.append(~u)
            stack.extend(reversed(suffix_tree[u]))

    bad_out = [[] for _ in range(n)]
    bad_in = [[] for _ in range(n)]
    for u in range(1, n):
        for v, w in graph[u]:
            if v and to_root[u] + from_root[v] > w:
                bad_out[u].append(v)
                bad_in[v].append(u)
    del graph, reverse, suffix_tree, to_root, from_root

    prefix = [False] * n
    prefix[0] = True
    invalid = sum(suffix_depth[u] < 0 for u in range(1, n))
    deepest = [(-suffix_depth[u], u) for u in range(1, n) if suffix_depth[u] >= 0]
    latest = [(-tin[u], u) for u in range(1, n) if suffix_depth[u] >= 0]
    earliest_end = [(tout[u], u) for u in range(1, n) if suffix_depth[u] >= 0]
    heapq.heapify(deepest)
    heapq.heapify(latest)
    heapq.heapify(earliest_end)
    crossing = 0
    answer = []
    stack = [0]
    while stack:
        code = stack.pop()
        if code < 0:
            u = ~code
            for v in bad_out[u]:
                if not prefix[v]:
                    crossing -= 1
            for v in bad_in[u]:
                if prefix[v]:
                    crossing += 1
            prefix[u] = False
            if suffix_depth[u] < 0:
                invalid += 1
            else:
                heapq.heappush(deepest, (-suffix_depth[u], u))
                heapq.heappush(latest, (-tin[u], u))
                heapq.heappush(earliest_end, (tout[u], u))
            continue
        u = code
        if u:
            prefix[u] = True
            if suffix_depth[u] < 0:
                invalid -= 1
            for v in bad_out[u]:
                if not prefix[v]:
                    crossing += 1
            for v in bad_in[u]:
                if prefix[v]:
                    crossing -= 1
        if invalid == 0 and crossing == 0:
            remaining = n - 1 - prefix_depth[u]
            good = remaining == 0
            if remaining:
                for heap in (deepest, latest, earliest_end):
                    while heap and prefix[heap[0][1]]:
                        heapq.heappop(heap)
                t = deepest[0][1]
                good = (suffix_depth[t] == remaining and
                        -latest[0][0] == tin[t] and
                        earliest_end[0][0] > tin[t])
            if good:
                answer.append(u + 1)
        if u:
            stack.append(~u)
        stack.extend(reversed(prefix_tree[u]))
    print(len(answer))
    print(*answer)


if __name__ == '__main__':
    solve()
