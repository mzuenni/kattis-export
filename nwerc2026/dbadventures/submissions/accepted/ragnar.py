#!/usr/bin/env python3

n = int(input())
p = {int(x): i for (i, x) in enumerate(input().split())}
q = [p[int(x)] for x in input().split()]
c = [0] * n
for i in range(n):
    c[(q[i] - i) % n] += 1

print(n - max(c))
