#!/usr/bin/env python3
from math import ceil

c, d, x, p = map(int, input().split())
x = ceil(x / p)

if c == 0:
    # No guaranteed explosions.
    # Optimal distribution of the sticks of dynamite is half-half (rounding one side up if $d$ is odd).
    c1 = 0
    d1 = d // 2
elif 2 * x == c + 2 * d and x % 2 == 0:
    # Edge case: what if we have exactly enough explosive power? ($2x = (c + 2d)p$)
    # The general strategy in `else:` below works if the targets require an odd number of bombs with power $p$.
    #   But not if the targets require an even number of bombs ($⌊x/p⌋ % 2 == 0$)…
    # We know: the number of slabs of C4 is even.
    # First target: _two_ slabs of C4, topped up with dynamite sticks until power $x$.
    #   If we do not have enough dynamite sticks, top up with more slabs of C4.
    # Second target: all remaining explosives.
    #   The second target is not destroyed when all C4 is at the first target, but its probability is maximized.
    d1 = min(d - 1, (x - 1) // 2)
    c1 = max(2, x - 2 * d1)
else:
    # First target: one slab of C4, topped up with dynamite sticks until power $x$.
    #   If we do not have enough dynamite sticks, top up with more slabs of C4.
    # Second target: all remaining explosives.
    #   The second target is not destroyed when all C4 is at the first target, but its probability is maximized.
    d1 = min(d, x // 2)
    c1 = max(1, x - 2 * d1)

print(c1, d1, c - c1, d - d1)
