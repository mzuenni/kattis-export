#!/usr/bin/env python3

n, m, k = map(int, input().split())
adj = [[] for _ in range(n+1)]
for _ in range(m):
  v = list(map(int, input().split()))[1:]
  s = 2*len(v) - 2
  def f(i):
    i %= s
    return v[i] if i < len(v) else v[len(v)-2-i]
  for i in range(s):
    adj[f(i)].append(f(i+k))

reach = [False] * (n+1)
reach[1] = True
todo = [1]
for a in todo:
  for b in adj[a]:
    if not reach[b]:
      reach[b] = True
      todo.append(b)

print('possible' if reach[n] else 'impossible')
