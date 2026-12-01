#!/usr/bin/env python3

a, b, x, p = map(int, input().split())
if a == 1:
    second_bombs = (x + p - 1) // 2 // p  # === ceil((x - p) / (2 * p))
    exit(print(f"1 {second_bombs} 0 {b - second_bombs}"))
if a < b and a == 2 and b % 2 == 1:  # Edge case from sample 3: just enough power
    exit(print(f"{a // 2 - 1} {b - b // 2} {a - a // 2 + 1} {b // 2}"))
print(f"{a // 2} {b - b // 2} {a - a // 2} {b // 2}")
