from itertools import chain
c, d, x, p = map(int, input().split())
for c1 in chain(reversed(range(1, c)), (c, 0)):
    for offset in 0, -1:
        d1 = (x - c1 * p + 2 * p + offset) // (2 * p)
        c2, d2 = c - c1, d - d1
        if c == 0:
            d1, d2 = d // 2, (d + 1) // 2
        if d1 >= 0 and c2 >= 0 and d2 >= 0 and c2*p + d2*2*p >= x:
            print(c1, d1)
            print(c2, d2)
            exit()
