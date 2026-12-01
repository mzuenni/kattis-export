n = int(input())
cars = sorted(
    (tuple(map(int, input().split())) for _ in range(n)),
    key=lambda xv: (xv[1], xv[0])
)

lo, hi = 0, 10**9+10
while hi - lo > 1e-7 * max(1, abs((lo + hi) / 2)):
    t = (lo + hi) / 2
    last = cars[0][1]*t+cars[0][0]
    for i in range(1,n):
        x,v = cars[i]
        cur = v*t+x
        if last>cur:
            lo = t
            break
        last=cur
    else:
        hi = t


print(lo)