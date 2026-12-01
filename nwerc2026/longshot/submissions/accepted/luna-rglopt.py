import sys
from bisect import bisect_left


def partitions(values):
    """All unordered partitions of a short list, represented by sorted sums."""
    result = []
    group_sums = []

    def build(i):
        if i == len(values):
            result.append(tuple(sorted(group_sums)))
            return
        x = values[i]
        for j in range(len(group_sums)):
            group_sums[j] += x
            build(i + 1)
            group_sums[j] -= x
        group_sums.append(x)
        build(i + 1)
        group_sums.pop()

    build(0)
    return sorted(set(result))


def bounds(skills, k):
    n = len(skills)
    total = sum(skills)
    loads = [0] * k
    for x in skills:
        loads[min(range(k), key=loads.__getitem__)] += x
    lower = min(loads)
    # For any 0 <= r < k, at most r groups contain one of skills[:r], so at
    # least k - r groups are formed purely from skills[r:].
    upper = total // k
    rem_sum = total
    for r in range(k):
        rem_k = k - r
        cnt = (n - r) // rem_k
        upper = min(upper, rem_sum // rem_k, sum(skills[r : r + cnt]))
        rem_sum -= skills[r]
    return lower, upper


def make_dominance_index(points, dimensions):
    """For each coordinate and threshold, bitset of points above threshold."""
    values_by_coordinate = []
    bitsets_by_coordinate = []
    for j in range(dimensions):
        buckets = {}
        for i, point in enumerate(points):
            value = point[j]
            buckets[value] = buckets.get(value, 0) | (1 << i)
        coordinates = sorted(buckets)
        cumulative = [0] * len(coordinates)
        bits = 0
        for i in range(len(coordinates) - 1, -1, -1):
            bits |= buckets[coordinates[i]]
            cumulative[i] = bits
        values_by_coordinate.append(coordinates)
        bitsets_by_coordinate.append(cumulative)
    return values_by_coordinate, bitsets_by_coordinate


def partition_minimum(left_parts, right_parts, skills, k, lower, upper):
    """Maximum min group-sum over k-way partitions, by meet in the middle.

    A partition of all players induces one partition of each half. If the
    half-group sums are sorted ascending on the left and descending on the
    right, pairing them in that order maximizes the smallest combined sum.
    """
    left = [
        (0,) * (k - len(p)) + p
        for p in left_parts
        if len(p) <= k
    ]
    right = [
        tuple(reversed((0,) * (k - len(p)) + p))
        for p in right_parts
        if len(p) <= k
    ]
    values, bitsets = make_dominance_index(right, k)
    all_right = (1 << len(right)) - 1

    def feasible(target):
        for a in left:
            possible = all_right
            for j, amount in enumerate(a):
                need = target - amount
                coords = values[j]
                index = bisect_left(coords, need)
                if index == len(coords):
                    possible = 0
                    break
                if index:
                    possible &= bitsets[j][index]
                    if not possible:
                        break
            if possible:
                return True
        return False

    lo, hi = lower, upper
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if feasible(mid):
            lo = mid
        else:
            hi = mid - 1
    return lo


def maximum_probability(skills, width, d):
    total = sum(skills)
    if total >= width:
        return 1.0

    skills.sort(reverse=True)
    n = len(skills)
    left_parts = partitions(skills[: n // 2])
    right_parts = partitions(skills[n // 2 :])
    window = 2 * d
    uncovered = width - total

    # Bound the best possible worst-case uncovered length for each k-way
    # partition. Compute exact T[k] only while it can still improve the best.
    candidates = []
    best = float(window)
    for k in range(1, n + 1):
        lower, upper = bounds(skills, k)
        offset = uncovered / (k + 1)
        best_lower = max(offset, window - upper)
        best_upper = max(offset, window - lower)
        best = min(best, best_upper)
        candidates.append((best_lower, k, lower, upper, offset))

    candidates.sort()
    for best_lower, k, lower, upper, offset in candidates:
        if best_lower >= best:
            break
        if lower == upper:
            t = lower
        else:
            t = partition_minimum(left_parts, right_parts, skills, k, lower, upper)
        worst_uncovered = max(offset, window - t)
        if worst_uncovered < best:
            best = worst_uncovered

    return max(0.0, (window - best) / window)


def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, width, d = data[:3]
    skills = data[3 : 3 + n]
    print(f"{maximum_probability(skills, width, d):.10f}")


if __name__ == "__main__":
    solve()
