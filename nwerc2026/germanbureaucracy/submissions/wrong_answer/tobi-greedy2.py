n, m = map(int, input().split())
s = [input() for _ in range(n)]

c = [0] * 3
for i in range(n):
    c[i%3] += s[i].count('.') - s[i].count('.#.')

j = c.index(max(c))
for i in range(n):
    if i % 3 == j:
        print(s[i].replace('.#.', '.##'))
    else:
        print('#'*m)