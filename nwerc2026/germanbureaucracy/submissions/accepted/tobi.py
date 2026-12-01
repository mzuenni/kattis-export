n, m = map(int, input().split())
s = [list(input()) for _ in range(n)]

c = [0] * 4
for i in range(n):
    o = 2 if i % 4 in (2, 3) else 0
    for j in range(m):
        c[(j-o)%4] += s[i][j] == '.'

k = c.index(max(c))
for i in range(n):
    o = 2 if i % 4 in (2, 3) else 0
    for j in range(m):
        if (j-o)%4 != k:
            s[i][j] = '#'

for i in range(n):
    print(''.join(s[i]))