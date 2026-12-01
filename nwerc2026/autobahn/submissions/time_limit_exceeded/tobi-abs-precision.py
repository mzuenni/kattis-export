from itertools import pairwise

n = int(input())
cars = sorted(
    (tuple(map(int, input().split())) for _ in range(n)),
    key=lambda xv: (xv[1], xv[0])
)

lo, hi = 0, 10**9+10
while hi - lo > 1e-7:
    t = (lo + hi) / 2
    if all(x <= y for x, y in pairwise(v * t + x for x, v in cars)):
        hi = t
    else:
        lo = t

print(lo)