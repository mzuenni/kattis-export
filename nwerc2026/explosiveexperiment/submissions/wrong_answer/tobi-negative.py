a, b, x, p = map(int, input().split())
for a1 in 1, 2, a // 2, 0:
    b1 = (x - a1 * p + 2 * p - 1) // (2 * p)
    a2, b2 = a - a1, b - b1
    if a == 0:
        b1, b2 = b // 2, (b + 1) // 2
    if a2 >= 0 and b2 >= 0 and a2*p + b2*2*p >= x:
        # Forgot to check whether a1, b1, a2, or b2 are negative
        print(a1, b1)
        print(a2, b2)
        exit()
