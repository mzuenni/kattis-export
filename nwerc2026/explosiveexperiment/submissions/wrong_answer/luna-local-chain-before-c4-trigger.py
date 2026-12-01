import sys


def main():
    c, d, x, p = map(int, sys.stdin.buffer.read().split())
    need = (x + p - 1) // p

    # A site with at least `need` C4 slabs succeeds with certainty.
    if c >= 2 * need:
        print(need, 0, need, 0)
        return

    # If C4 can make one site certain, give it exactly that much. Put all
    # dynamite at the other site; its success probability is 1 - 2**(-d).
    if c >= need:
        other_c4 = max(0, need - 2 * d)
        print(need, 0, other_c4, d)
        return

    # Here neither site can be deterministic. For q local sticks, the site's
    # probability is 1 - 2**(-q), provided c4 + 2*q >= need. Use all sticks.
    # The product is maximized by splitting q as evenly as possible, since
    # 2**(-q1) + 2**(-q2) is minimized at the balanced split.
    d1 = d // 2
    d2 = d - d1
    c1 = max(0, need - 2 * d1)
    c2 = max(0, need - 2 * d2)
    print(c1, d1, c2, d2)


if __name__ == '__main__':
    main()
