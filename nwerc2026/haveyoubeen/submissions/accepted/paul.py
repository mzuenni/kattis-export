#!/usr/bin/env python3

s = ['NWERC'.index(c) for c in input()]
print(1 + sum(j-i != 1 for i, j in zip(s, s[1:])))
