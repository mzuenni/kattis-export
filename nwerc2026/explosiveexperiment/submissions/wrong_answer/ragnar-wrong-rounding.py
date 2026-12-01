#!/usr/bin/env python3

a, b, x, p = map(int, input().split())

if a == 0:
    print(0, b // 2)
    print(0, (b + 1) // 2)
    exit(0)


if a >= 2:
    # TODO This might be wrong actually
    print(a // 2, (b + 1) // 2)
    print((a + 1) // 2, b // 2)
    exit(0)

if a == 1:
    b1 = (x - p + 1) // (2 * p)
    print(1, b1)
    print(0, b - b1)
    exit(0)
