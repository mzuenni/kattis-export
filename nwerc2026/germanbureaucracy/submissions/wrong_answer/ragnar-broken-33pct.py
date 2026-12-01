#!/usr/bin/env python3

h, w = map(int, input().split())
grid = [input() for _ in range(h)]

cnt = [[0, 0, 0]]
for r in range(h):
    for c in range(w):
        if grid[r][c] == ".":
            cnt[r % 1][c % 3] += 1
mx = -1
x = 0
y = 0
for i in range(1):
    for j in range(3):
        if cnt[i][j] > mx:
            mx = cnt[i][j]
            x = i
            y = j
for r in range(h):
    for c in range(w):
        if c % 3 != y or grid[r][c] == "#":
            print("#", end="")
        else:
            print(".", end="")
    print()
