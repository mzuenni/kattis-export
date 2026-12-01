#!/usr/bin/env python3

h, w = map(int, input().split())
grid = [input() for _ in range(h)]

cnt = [[0, 0], [0, 0]]
for r in range(h):
    for c in range(w):
        if grid[r][c] == ".":
            cnt[r // 2 % 2][c // 2 % 2] += 1
mx = -1
x = 0
y = 0
for i in range(2):
    for j in range(2):
        if cnt[i][j] > mx:
            mx = cnt[i][j]
            x = i
            y = j
for r in range(h):
    for c in range(w):
        if r // 2 % 2 != x or c // 2 % 2 != y or grid[r][c] == "#":
            print("#", end="")
        else:
            print(".", end="")
    print()
