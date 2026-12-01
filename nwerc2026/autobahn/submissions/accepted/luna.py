import sys

def cross(a, b, c):
    return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n = data[0]
    cars = sorted(zip(data[1::2], data[2::2]))  # (initial position, speed)
    answer = 0.0

    def solve(lo, hi):
        nonlocal answer
        if hi - lo == 1:
            return [cars[lo]]
        mid = (lo + hi) >> 1
        left = solve(lo, mid)
        right = solve(mid, hi)

        # For each faster car in the left half, query slower cars in the
        # right half. Sweep speeds and maintain their upper convex hull in
        # (speed, position) coordinates.
        hull = []
        rp = 0
        q = 0
        while q < len(left):
            xq, vq = left[q]
            while rp < len(right) and right[rp][1] < vq:
                v = right[rp][1]
                best_x = right[rp][0]
                rp += 1
                while rp < len(right) and right[rp][1] == v:
                    if right[rp][0] > best_x:
                        best_x = right[rp][0]
                    rp += 1
                pt = (v, best_x)
                while len(hull) >= 2 and cross(hull[-2], hull[-1], pt) >= 0:
                    hull.pop()
                hull.append(pt)

            # Same-speed cars have the same eligible set; query each since
            # their initial positions can differ.
            end = q + 1
            while end < len(left) and left[end][1] == vq:
                end += 1
            if hull:
                for idx in range(q, end):
                    xq, vq = left[idx]
                    a, b = 0, len(hull) - 1
                    while a < b:
                        m = (a + b) >> 1
                        p1 = hull[m]
                        p2 = hull[m + 1]
                        lhs = (p1[1] - xq) * (vq - p2[0])
                        rhs = (p2[1] - xq) * (vq - p1[0])
                        if lhs <= rhs:
                            a = m + 1
                        else:
                            b = m
                    v, x = hull[a]
                    t = (x - xq) / (vq - v)
                    if t > answer:
                        answer = t
            q = end

        # Merge the speed-sorted lists for the parent recursion level.
        merged = []
        i = j = 0
        while i < len(left) and j < len(right):
            if left[i][1] <= right[j][1]:
                merged.append(left[i]); i += 1
            else:
                merged.append(right[j]); j += 1
        if i < len(left): merged.extend(left[i:])
        if j < len(right): merged.extend(right[j:])
        return merged

    solve(0, n)
    print(f'{answer:.10f}')

if __name__ == '__main__':
    main()
