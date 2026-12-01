import sys


def main():
    c, d, x, p = map(int, sys.stdin.buffer.read().split())
    need = (x + p - 1) // p

    if c == 0:
        # With no C4, each site needs ceil(need/2) sticks and succeeds if
        # at least one local stick ignites. Balance d to maximize the product.
        d1 = d // 2
        d2 = d - d1
        print(0, d1, 0, d2)
        return

    if c >= 2:
        # Try to make both sites certain. A C4 slab starts that site's chain,
        # so each site needs max(1, need - 2*d_i) C4 slabs for a split d_i.
        # This requirement is convex in d_i, so a balanced split minimizes it.
        d1 = d // 2
        d2 = d - d1
        c1 = max(1, need - 2 * d1)
        c2 = max(1, need - 2 * d2)
        if c1 + c2 <= c:
            print(c1, d1, c2, d2)
            return

    # Otherwise make one site certain with C4 and put the remaining dynamite
    # at the other site, which then succeeds with probability 1 - 2**(-d2).
    c1 = min(c, need)
    d1 = max(0, (need - c1 + 1) // 2)
    d2 = d - d1
    print(c1, d1, 0, d2)


if __name__ == '__main__':
    main()
