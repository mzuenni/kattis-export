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


def complement_maxima(tree, order, values, eligible):
    # For each u, max value outside the root-to-u path.
    n = len(tree)
    baseline = max((values[u] for u in range(1, n) if eligible[u] < 0), default=-10**30)
    subtree = values[:]
    for u in reversed(order):
        for v in tree[u]:
            if subtree[v] > subtree[u]:
                subtree[u] = subtree[v]
    outside = [baseline] * n
    result = [baseline] * n
    for u in order:
        first = second = -10**30
        for v in tree[u]:
            x = subtree[v]
            if x >= first:
                second = first
                first = x
            elif x > second:
                second = x
        above = outside[u]
        result[u] = max(above, first)
        for v in tree[u]:
            sibling = second if subtree[v] == first else first
            outside[v] = max(above, sibling)
    return result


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
    order = [0]
    for u in order:
        order.extend(prefix_tree[u])
    deepest = complement_maxima(prefix_tree, order,
                                [suffix_depth[u] * n + u for u in range(n)], prefix_depth)
    latest = complement_maxima(prefix_tree, order, tin, prefix_depth)
    earliest_end = complement_maxima(prefix_tree, order, [-x for x in tout], prefix_depth)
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
                t = deepest[u] % n
                good = (suffix_depth[t] == remaining and
                        latest[u] == tin[t] and
                        -earliest_end[u] > tin[t])
            if good:
                answer.append(u + 1)
        if u:
            stack.append(~u)
        stack.extend(reversed(prefix_tree[u]))
    print(len(answer))
    print(*answer)


if __name__ == '__main__':
    solve()
