a, b, x, p=map(int,input().split())
if a == 0:
    print(0, b//2, 0, b-b//2)
else:
    for ax in (1, 2, 0):
        b1 = max(0, min(b, (x - ax*p + 2*p-1) // (2*p)))
        a1 = max(ax, min(a, (x - b1*2*p + p) // p))  # `p` instead of `p-1`
        a2, b2 = a-a1, b-b1
        if a1*p+b1*2*p < x or a2*p+b2*2*p < x:
            continue
        print(a1, b1, a2, b2)
        break
