n = int(input())
cars = sorted(
    (tuple(map(int, input().split())) for _ in range(n)),
    key=lambda xv: (xv[1], xv[0])
)

lo, hi = 0, 10**9+10
while hi - lo > 1e-7 * max(1, abs((lo + hi) / 2)):
    t = (lo + hi) / 2
    pos = [v * t + x for x, v in cars]
    if sorted(pos) == pos:
        hi = t
    else:
        lo = t

print(lo)