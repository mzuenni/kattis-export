#!/usr/bin/env python3

n, k = map(int, input().split())

xs = sorted(list(map(int, input().split())))

needed = 0
for d in range(1, n + 1):
    x = xs[d - 1]
    if x < d:
        if d > 2 * x:
            print("impossible")
            exit()
        needed += 2 * (d - x)
        if needed > d * k - k * (k - 1) // 2:
            print("impossible")
            exit()
print("possible")

# 1 2 3
# 1 1 1
