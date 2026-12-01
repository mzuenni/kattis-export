#!/usr/bin/env python3
import itertools
import math

def is_prime(n):
  return n >= 2 and not any(n%k == 0 for k in range(2, math.isqrt(n) + 1))

def numbers(digits):
  for k in range(42):
    for extra in map(list, itertools.product(digits, repeat=k)):
      if sum(digits + extra) % 3 != 0:
        for perm in itertools.permutations(digits + extra):
          if perm[0] != 0:
            yield int(''.join(map(str, perm)))

def solve(digits):
  if len(digits) == 1:
    return [None, 11, 2, 3, None, 5, None, 7, None, None][digits[0]]
  if math.gcd(*digits) > 1:
    return None
  if not (set(digits) & {1, 3, 7, 9}):
    return None
  return next(filter(is_prime, numbers(digits)))

input()
if (res := solve([int(x) for x in input().split()])) is None:
  print('impossible')
else:
  print(res)
