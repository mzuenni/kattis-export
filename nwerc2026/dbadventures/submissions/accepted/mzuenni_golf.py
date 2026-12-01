n=int(input())
i=lambda:enumerate(input().split())
p={x:j for j,x in i()}
g=[0]*n
for j,x in i():g[p[x]-j]+=1
print(n - max(g))
