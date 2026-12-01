def tile(x, y):
    sol = []
    water = 0
    for i in range(n):
        row = []
        for j in range(m):
            if grid[i][j] == '.' and i%2 == x and (j//2+i//2)%2 == y:
                water += 1
                row.append('.')
            else:
                row.append('#')
        sol.append(row)
    return  sol, water

n,m = map(int,input().split())
grid = [list(input()) for _ in range(n)]

best = -1
ans = []
for x in range(2):
    for y in range(2):
        temp, w = tile(x,y)
        if w > best:
            best = w
            ans = temp

for v in ans:
    print("".join(v))


