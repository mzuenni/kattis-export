import sys

def fwht(a):
    n = len(a)
    step = 1
    while step < n:
        block = step << 1
        for base in range(0, n, block):
            for j in range(step):
                x = a[base + j]
                y = a[base + step + j]
                a[base + j] = x + y
                a[base + step + j] = x - y
        step = block

def main():
    tok = iter(sys.stdin.buffer.read().decode().split())
    n = int(next(tok)); s = int(next(tok))
    names = [next(tok) for _ in range(s)]
    ids = {name: i for i, name in enumerate(names)}
    masks = []
    for _ in range(n):
        k = int(next(tok)); m = 0
        for __ in range(k):
            m |= 1 << (s - 1 - ids[next(tok)])
        masks.append(m)

    # Expected number of opponents who beat each mask when the selected
    # spell subset produces a decisive duel. For each first differing spell r,
    # use the XOR Hamming kernel on the prefix through r.
    wins = [0.0] * (1 << s)
    for r in range(s):
        length = r + 1
        size = 1 << length
        freq = [0.0] * size
        shift = s - length
        for m in masks:
            p = m >> shift
            if p >> r & 1:
                freq[p] += 1.0
        ker = [2.0 ** (-p.bit_count()) for p in range(size)]
        fwht(freq); fwht(ker)
        for j in range(size): freq[j] *= ker[j]
        fwht(freq)
        scale = 1.0 / size
        for j in range(1 << r):
            wins_by_prefix = freq[j] * scale
            # Add this spell's decisive contribution to every full mask
            # sharing prefix j and having bit r equal to zero.
            lowbits = s - r - 1
            base = j << (lowbits + 1)
            for suffix in range(1 << lowbits):
                wins[base | suffix] += wins_by_prefix

    # The remaining probability is a draw: no differing spell was selected.
    # Maintain its prefix sum using the Kronecker structure of
    # 2^(-popcount(x xor y)), splitting the spell mask in half.
    half = s // 2
    lowbits = s - half
    H, L = 1 << half, 1 << lowbits
    try:
        import numpy as np
        lo_xor = np.bitwise_xor(np.arange(L, dtype=np.int32)[:, None],
                                np.arange(L, dtype=np.int32)[None, :])
        hi_xor = np.bitwise_xor(np.arange(H, dtype=np.int32)[:, None],
                                np.arange(H, dtype=np.int32)[None, :])
        lo_kernel = np.array([2.0 ** (-x.bit_count()) for x in range(L)])
        hi_kernel = np.array([2.0 ** (-x.bit_count()) for x in range(H)])
        lo_table = lo_kernel[lo_xor]
        hi_table = hi_kernel[hi_xor]
        g = np.zeros((H, L), dtype=np.float64)
        tie = [0.0] * n
        for i, m in enumerate(masks):
            hi, lo = m >> lowbits, m & (L - 1)
            tie[i] = float(np.dot(hi_table[hi], g[:, lo]))
            g[hi] += lo_table[lo]
    except ImportError:
        lo_kernel = [2.0 ** (-x.bit_count()) for x in range(L)]
        hi_kernel = [2.0 ** (-x.bit_count()) for x in range(H)]
        g = [[0.0] * L for _ in range(H)]
        tie = [0.0] * n
        for i, m in enumerate(masks):
            hi, lo = m >> lowbits, m & (L - 1)
            for a in range(H):
                tie[i] += hi_kernel[hi ^ a] * g[a][lo]
            row = g[hi]
            for z in range(L): row[z] += lo_kernel[lo ^ z]

    # A student ranks after every opponent who beats them in expectation,
    # plus earlier-numbered opponents tied with them for this subset.
    print(' '.join(f'{1.0 + wins[m] + tie[i]:.10f}' for i, m in enumerate(masks)))

if __name__ == '__main__':
    main()
