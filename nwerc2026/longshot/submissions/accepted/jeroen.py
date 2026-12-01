
"""
This solution has complexity O(3^n)
And it has a good constant!
The one trick which makes it fast, is that it has the option, given a mask of bits that is left, to always take the highest bit inside the mask.
This means that dp[j][i] has only 2^(n-j) reachable states, so this makes a geometric sum appear.
"""
import sys
 
n, w, d = map(int, input().split())
s = list(map(int, input().split()))
total = sum(s)
if total >= w:
    print("1")
    sys.exit()
full = (1 << n) - 1
subset_sum = [0] * (1 << n)
for i in range(1, 1 << n):
    for j in range(n):
        if (1 << j) & i:
            subset_sum[i] = subset_sum[i ^ (1 << j)] + s[j]
            break
dp = [[-1] * (1 << n) for _ in range(n + 2)]
dp[0][0] = w
for j in range(n + 1):
    for i in range(full):
 
        if dp[j][i] >= 0:
            rest = i ^ full
            at = 1 << (n - 1)
            while not (at & rest):
                at //= 2
            rest ^= at
            k = rest
            while True:  # optimize this loop a lot for j is big, by
                # add this subset!
                to = i | k | at
                dp[j + 1][to] = max(dp[j + 1][to], min(dp[j][i], subset_sum[k | at]))
                if k == 0:
                    break
                k = (k - 1) & rest
left = w - total
probbad = 1.0
for j in range(1, n + 1):
    uncov = max(2 * d - dp[j][full], left / (j + 1))
    probbad = min(probbad, uncov / (2 * d))
print(f"{(1 - probbad):.15f}")
"""
3 10 5
2 3 7
"""