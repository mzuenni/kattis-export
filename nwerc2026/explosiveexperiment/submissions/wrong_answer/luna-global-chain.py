import sys


def main():
    c, d, x, p = map(int, sys.stdin.buffer.read().split())
    need = (x + p - 1) // p

    # If C4 alone can destroy both targets, this gives probability 1.
    if c >= 2 * need:
        print(need, 0, need, 0)
        return

    # Otherwise the no-explosion event cannot destroy both targets. Under the
    # chain reaction rule, any initial explosion makes every assigned stick
    # explode, so we need a split with c_i + 2*d_i >= need at both targets.
    # Use all d sticks: this maximizes the probability that the chain starts.
    # For a chosen split q / (d-q), the minimum C4 needed is piecewise linear.
    candidates = {0, d}
    for kink in (need / 2, d - need / 2):
        base = int(kink)
        for q in range(base - 2, base + 3):
            if 0 <= q <= d:
                candidates.add(q)

    for d1 in candidates:
        d2 = d - d1
        c1 = max(0, need - 2 * d1)
        c2 = max(0, need - 2 * d2)
        if c1 + c2 <= c:
            print(c1, d1, c2, d2)
            return


if __name__ == '__main__':
    main()
