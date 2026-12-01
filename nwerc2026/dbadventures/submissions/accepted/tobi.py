n = int(input())
p = list(map(int, input().split()))
q = list(map(int, input().split()))

ip = sorted(range(n), key=lambda i: p[i])
iq = sorted(range(n), key=lambda i: q[i])

c = [0]*n
for i in range(n):
    c[(ip[i]-iq[i])%n] += 1

print(n - max(c))