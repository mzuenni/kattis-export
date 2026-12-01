#!/usr/bin/env python3

k = 252

who = input()
if who == 'Alice':
  s = input()
  print('1' + s + '1' + '0' * (3*k - len(s) - 2))
elif who == 'Bob':
  s = input()
  print('1' + s + '1' + '0' * (4*k - len(s) - 2))
else:
  s = input()
  dp = [0]
  for i in range(8*k):
    dp.append(dp[-1] + int(s[i]))
  for u in range(3*k):
    for v in range(4*k):
      if all(s[i] == '1' for i in range(u, 8*k, 3*k)):
        if all(s[i] == '1' for i in range(v, 8*k, 4*k)):
          def bad(p, q):
            lo = max(0, u+(3*p+1)*k, v+(4*q+1)*k)
            hi = min(8*k, u+3*(p+1)*k, v+4*(q+1)*k)
            return lo <= hi and dp[lo] < dp[hi]
          if not any(bad(p, q) for p in range(-1, 3) for q in range(-1, 2)):
            a, b = ['?'] * 3*k, ['?'] * 4*k
            for i in range(8*k):
              ia, ib = (i-u) % (3*k), (i-v) % (4*k)
              if ia < k and ib >= k:
                a[ia] = s[i]
              if ia >= k and ib < k:
                b[ib] = s[i]
            for t in [a, b]:
              while t[-1] in '0?':
                t.pop()
              print(''.join(t[1:-1]))
