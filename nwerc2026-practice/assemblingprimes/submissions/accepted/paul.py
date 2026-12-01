#!/usr/bin/env python3
import itertools
import math

def is_prime(n):
  return n >= 2 and all(n%k != 0 for k in range(2, 1 + math.isqrt(n)))

attempts = 10**6
input()
digits = list(map(int, input().split()))

def rec(n, i, used_digits, x):
  global attempts
  if n-i < len(digits) - len(used_digits):
    return
  if i == n:
    if is_prime(x):
      print(x)
      exit(0)
    attempts -= 1
    if attempts == 0:
      print('impossible')
      exit(0)
  else:
    for d in digits:
      if i == d == 0:
        continue
      rec(n, i+1, used_digits | {d}, 10*x+d)

for n in range(len(digits), 20):
  if n == len(digits) == 10:
    continue
  rec(n, 0, set(), 0)
print('impossible')
