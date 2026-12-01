from itertools import product
n,m = map(int,input().split())
g=[list(input()) for i in range(n)]
def w(g): return sum(i.count('.') for i in g)
for o in range(4):
    ng = [['#']*m for i in range(n)]
    for x,y in [(0,0),(1,0),(2,2),(3,2)]:
        for i,j in product(range(x,n,4),range((y+o)%4,m,4)):
            if g[i][j]=='.': ng[i][j]='.'
    if w(ng)*4>=w(g):
        for row in ng: print(''.join(row))
        break
