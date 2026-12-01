import sys
from collections import deque


def solve(data):
    vals = list(map(int, data.split()))
    n, k = vals[0], vals[1]
    parents = [p - 1 for p in vals[2:]]

    children = [[] for _ in range(n)]
    for v, p in enumerate(parents, 1):
        children[p].append(v)

    # Original subtree sizes.
    size = [1] * n
    for v in range(n - 1, 0, -1):
        size[parents[v - 1]] += size[v]

    # dp[u][t]: maximum additional heads from t cuts in a single copy of
    # subtree u, including cuts at u itself (u != root).
    dp = [None] * n

    for u in range(n - 1, -1, -1):
        # inside[t]: maximum additional heads from t cuts strictly below u,
        # while keeping this copy of u intact.
        inside = [0]
        for v in children[u]:
            child_dp = dp[v]
            if not children[v]:
                # A leaf child can contribute exactly j heads with j cuts.
                # Convolution with [0, 1, ..., k] is a prefix maximum.
                new_len = min(k + 1, len(inside) + k)
                merged = [0] * new_len
                best = -10**1000
                for t in range(new_len):
                    i = min(t, len(inside) - 1)
                    if inside[i] - i > best:
                        best = inside[i] - i
                    merged[t] = t + best
                inside = merged
                continue

            new_len = min(k + 1, len(inside) + len(child_dp) - 1)
            merged = [-1] * new_len
            for i, x in enumerate(inside):
                upto = min(len(child_dp) - 1, k - i)
                for j in range(upto + 1):
                    candidate = x + child_dp[j]
                    if candidate > merged[i + j]:
                        merged[i + j] = candidate
            inside = merged

        if u == 0:
            dp[u] = inside
            continue

        # If x cuts are spent below u, its copies have size size[u]+inside[x].
        # Each of the remaining cuts at u duplicates one such copy. For each x
        # this is a line in t, so a monotone convex hull computes all budgets.
        hull = deque()
        result = [0] * (k + 1)
        for t in range(k + 1):
            if t < len(inside):
                extra = inside[t]
                slope = size[u] + extra
                intercept = extra - t * slope

                if hull and hull[-1][0] == slope:
                    if hull[-1][1] >= intercept:
                        slope = None
                    else:
                        hull.pop()
                if slope is not None:
                    while len(hull) >= 2:
                        m1, b1 = hull[-2]
                        m2, b2 = hull[-1]
                        if (b1 - b2) * (slope - m2) >= (b2 - intercept) * (m2 - m1):
                            hull.pop()
                        else:
                            break
                    hull.append((slope, intercept))

            while len(hull) >= 2 and hull[1][0] * t + hull[1][1] >= hull[0][0] * t + hull[0][1]:
                hull.popleft()
            m, b = hull[0]
            result[t] = m * t + b
        dp[u] = result

    # The root itself cannot be cut. Its dp entry is precisely its descendants'
    # contribution; add the original n heads.
    return n + dp[0][k]


def main():
    answer = solve(sys.stdin.buffer.read())
    print(format(float(answer), ".10g"))


if __name__ == "__main__":
    main()
