#!/usr/bin/env python3
import sys

#
# Direct port of rgl.cc to python3.
#

input_data = sys.stdin.read().split()

iterator = iter(input_data)
n = int(next(iterator))
w = int(next(iterator))
d = float(next(iterator))
s = [int(next(iterator)) for _ in range(n)]
ss = sum(s)

if ss >= w:
  print("1")
  sys.exit(0)

states = 1 << n

# Avoid tuples for performance.
dp_a = [0] * states # Stores: number of groups of size >= mid
dp_b = [0] * states # Stores: pending group sum

lo = 0.0
hi = float(w)

for _ in range(70):
  mid = (lo + hi) / 2.0
  
  # Reset DP state arrays
  for i in range(states):
    dp_a[i] = 0
    dp_b[i] = 0
    
  for have in range(states):
    curr_a = dp_a[have]
    curr_b = dp_b[have]
    
    for i in range(n):
      next_state = have | (1 << i)
      if next_state != have:
        tot = curr_b + s[i]
        is_grp = 1 if tot >= mid else 0
        
        next_a = curr_a + is_grp
        next_b = 0 if is_grp else tot
        
        # Comparison: max(dp[nxt], (next_a, next_b))
        nxt_a_stored = dp_a[next_state]
        if (next_a > nxt_a_stored or 
           (next_a == nxt_a_stored and next_b > dp_b[next_state])):
          dp_a[next_state] = next_a
          dp_b[next_state] = next_b
          
  final_a = dp_a[states - 1]
  
  if final_a > 0 and final_a * (d * 2 - mid) + (d * 2 - mid) + ss >= w:
    lo = mid
  else:
    hi = mid

if hi < 1e-7:
  hi = 0.0

# Say hi
print(f"{hi / (d * 2):.8f}")
