#!/usr/bin/env python3

a, b, x, p = map(int, input().split())

if a == 0:
    print(0, b // 2)
    print(0, (b + 1) // 2)
    exit(0)

if a >= 2:
    a1 = a // 2
    b1 = max((x - a1 + p + 2 * p - 1) // (2 * p), 0)  # `a1 + p` instead of `a1 * p`
    a2 = a - a1
    b2 = b - b1
    # Such hack
    if a2 * p + b2 * 2 * p < x:
        a1 += 1
        b1 -= 1
        a2 -= 1
        b2 += 1
    print(a1, b1)
    print(a - a1, b - b1)
    exit(0)

if a == 1:
    b1 = (x - p + 2 * p - 1) // (2 * p)
    print(1, b1)
    print(0, b - b1)
    exit(0)
