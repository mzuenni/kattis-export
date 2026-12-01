n,m,k=map(int,input().split())
p=[*range(n+1)]
def find(u): 
    while p[u]!=u: p[u]=p[p[u]]; u=p[u]
    return u
for _ in range(m):
    s, *v = map(int,input().split())
    v = v + v[-2:0:-1]
    for x,y in zip(v,v[k%(2*s-2):] + v): p[find(x)]=find(y)
print((find(1)!=find(n))*"im" + "possible")