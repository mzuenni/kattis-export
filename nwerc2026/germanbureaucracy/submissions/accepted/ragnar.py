#!/usr/bin/env python3

h, w = map(int, input().split())
grid = [input() for _ in range(h)]

cnt = [0, 0, 0, 0]
for r in range(h):
    for c in range(w):
        if grid[r][c] == ".":
            cnt[(c + (r // 2) * 2) % 4] += 1
mx = -1
x = 0
for i in range(4):
    if cnt[i] > mx:
        mx = cnt[i]
        x = i
for r in range(h):
    for c in range(w):
        if (c + (r // 2) * 2) % 4 != x or grid[r][c] == "#":
            print("#", end="")
        else:
            print(".", end="")
    print()
