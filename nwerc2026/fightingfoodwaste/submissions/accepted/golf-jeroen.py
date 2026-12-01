n,k=map(int,input().split())
d=sorted(map(int,input().split()))
left,pref = 0,[0]*(n+1)
for i in range(n)[::-1]:
    infridge = max(0,i+1-d[i])*2
    if infridge>i+1: left=10**16
    pref[i]+=pref[i+1]+1
    pref[i-infridge]-=1
for i in range(n)[::-1]: left=max(left-k+pref[i],0)
print("im"*(left>0) + "possible")