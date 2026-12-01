import sys

def main():
    c, d, x, p = map(int, sys.stdin.buffer.read().split())
    need = (x + p - 1) // p

    # If a target gets q dynamite sticks, it needs max(0, need - 2q)
    # C4 slabs. The total C4 requirement is piecewise linear in the split
    # of the dynamite; its minimum occurs at an endpoint or a breakpoint.
    cand = {0, d}
    for v in (need / 2, d - need / 2):
        z = int(v)
        for q in range(z - 2, z + 3):
            if 0 <= q <= d:
                cand.add(q)

    for q1 in cand:
        q2 = d - q1
        c1 = max(0, need - 2 * q1)
        c2 = max(0, need - 2 * q2)
        if c1 + c2 <= c:
            print(c1, q1, c2, q2)
            return

if __name__ == '__main__':
    main()
