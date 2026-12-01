n = int(input())
p = [int(i)-1 for i in input().split()]
q = [int(i)-1 for i in input().split()]
pp = [0]*n
for i in range(n):
    pp[p[i]]+=i
    pp[q[i]]-=i

cnt = [0]*n
for i in pp:
    cnt[i%n]+=1
print(n - max(cnt))