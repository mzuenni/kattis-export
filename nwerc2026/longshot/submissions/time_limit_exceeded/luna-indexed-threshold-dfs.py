import sys
from bisect import bisect_left, bisect_right
from functools import lru_cache


def all_partition_minima(skills):
    """Return T[k]: best possible minimum group sum in a k-way partition."""
    skills.sort(reverse=True)
    n = len(skills)
    size = 1 << n

    subset_sum = [0] * size
    subset_min = [10**30] * size
    for mask in range(1, size):
        bit = mask & -mask
        i = bit.bit_length() - 1
        prev = mask ^ bit
        subset_sum[mask] = subset_sum[prev] + skills[i]
        subset_min[mask] = min(subset_min[prev], skills[i])

    # Minimal qualifying groups are indexed by their highest-index member
    # (the smallest remaining skill) and their minimum skill. For threshold q,
    # a group of sum z and minimum v is inclusion-minimal exactly when
    # q <= z <= q + v - 1.
    min_index = {value: i for i, value in enumerate(skills)}
    groups = [[[] for _ in range(n)] for _ in range(n)]
    for mask in range(1, size):
        pivot = mask.bit_length() - 1
        vi = min_index[subset_min[mask]]
        groups[pivot][vi].append((subset_sum[mask], mask))
    for row in groups:
        for entries in row:
            entries.sort()

    total = subset_sum[-1]
    answer = [0] * (n + 1)
    for k in range(1, n + 1):
        # A greedy assignment gives a feasible lower bound. The average and
        # the pigeonhole bound (one group has at most floor(n/k) items) give
        # valid upper bounds.
        loads = [0] * k
        for value in skills:
            j = min(range(k), key=loads.__getitem__)
            loads[j] += value
        lo = min(loads)
        hi = min(total // k, sum(skills[: n // k]))

        if lo < hi:
            def feasible(q):
                @lru_cache(None)
                def search(mask, need):
                    if need == 0:
                        return True
                    if mask.bit_count() < need or subset_sum[mask] < need * q:
                        return False

                    pivot = mask.bit_length() - 1
                    pivot_bit = 1 << pivot

                    # The pivot can be unused. Otherwise, put it in one
                    # inclusion-minimal group whose sum reaches q.
                    if search(mask ^ pivot_bit, need):
                        return True

                    for vi, entries in enumerate(groups[pivot]):
                        if not entries:
                            continue
                        value = skills[vi]
                        start = bisect_left(entries, (q, -1))
                        stop = bisect_right(entries, (q + value - 1, size))
                        for pos in range(start, stop):
                            group_sum, group_mask = entries[pos]
                            if group_mask & mask == group_mask:
                                if search(mask ^ group_mask, need - 1):
                                    return True
                    return False

                return search(size - 1, k)

            while lo < hi:
                mid = (lo + hi + 1) // 2
                if feasible(mid):
                    lo = mid
                else:
                    hi = mid - 1
        answer[k] = lo
    return answer


def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, width, d = data[0], data[1], data[2]
    skills = data[3:]
    total_skill = sum(skills)

    if total_skill >= width:
        print("1.0")
        return

    window = 2 * d
    uncovered = width - total_skill
    best_worst_uncovered = window

    t = all_partition_minima(skills)
    for k in range(1, n + 1):
        # For k groups of minimum total T[k], a maximum uncovered window U
        # is feasible exactly when uncovered <= (k+1)U and 2d-U <= T[k].
        u = max(uncovered / (k + 1), window - t[k])
        if u < best_worst_uncovered:
            best_worst_uncovered = u

    probability = max(0.0, (window - best_worst_uncovered) / window)
    print(f"{probability:.10f}")


if __name__ == "__main__":
    solve()
