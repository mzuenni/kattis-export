#!/usr/bin/env python3

def caesar(s, k):
  return ''.join(chr(97 + (ord(c) - 97 + k) % 26) for c in s)

who = input()
if who == 'Anna':
  s = input()
  print(caesar(s, 1), caesar(s, -1))
elif who == 'Ben':
  s = input()
  print(caesar(s, 2), caesar(s, -2))
else:
  s, t = input().split()
  for k in range(-4, 5):
    if caesar(s, k) == t:
      print('Anna' if abs(k) == 2 else 'Ben')
      print(caesar(s, k//2))
