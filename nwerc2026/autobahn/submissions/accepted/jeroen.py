n = int(input())
a = [tuple(map(int,input().split())) for i in range(n)]
a.sort(key=lambda x:(x[1],x[0]))
ans = 0.
for i in range(n-1):
    dx = a[i+1][0]-a[i][0]
    dv = a[i+1][1]-a[i][1]
    if dv>0 and dx*dv<0:
        ans = max(ans, -dx/dv)
print(ans)
