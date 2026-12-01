import sys
try:
    import numpy as np
except ImportError:
    np = None

def fwht(a):
    n = len(a)
    if np is not None:
        step = 1
        while step < n:
            blocks = a.reshape(-1, step << 1)
            left = blocks[:, :step].copy()
            right = blocks[:, step:].copy()
            blocks[:, :step] = left + right
            blocks[:, step:] = left - right
            step <<= 1
        return a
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
    mask_array = np.asarray(masks, dtype=np.int32) if np is not None else None

    # Expected number of opponents who beat each mask when the selected
    # spell subset produces a decisive duel. For each first differing spell r,
    # use the XOR Hamming kernel on the prefix through r.
    wins = [0.0] * (1 << s)
    for r in range(s):
        length = r + 1
        size = 1 << length
        shift = s - length
        if np is not None:
            pref = mask_array >> shift
            pref = pref[(pref & 1) != 0]
            freq = np.bincount(pref, minlength=size).astype(np.float64)
            ker = np.fromiter((2.0 ** (-p.bit_count()) for p in range(size)),
                              dtype=np.float64, count=size)
        else:
            freq = [0.0] * size
            for m in masks:
                p = m >> shift
                if p & 1: freq[p] += 1.0
            ker = [2.0 ** (-p.bit_count()) for p in range(size)]
        fwht(freq); fwht(ker)
        if np is not None:
            freq *= ker
        else:
            for j in range(size): freq[j] *= ker[j]
        fwht(freq)
        scale = 1.0 / size
        for j in range(1 << r):
            wins_by_prefix = float(freq[j << 1]) * scale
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
        if np is None:
            raise ImportError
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
        full_kernel = np.array([2.0 ** (-x.bit_count()) for x in range(1 << s)])
        block = 128
        for start in range(0, n, block):
            end = min(n, start + block)
            mb = np.asarray(masks[start:end], dtype=np.int32)
            hib = mb >> lowbits
            lob = mb & (L - 1)
            # Contributions from all earlier blocks.
            base = np.sum(hi_table[hib] * g[:, lob].T, axis=1)
            # Contributions from earlier people in this block.
            pair_xor = np.bitwise_xor(mb[:, None], mb[None, :])
            pair_values = full_kernel[pair_xor]
            within = np.tril(pair_values, k=-1).sum(axis=1)
            tie[start:end] = (base + within).tolist()
            # Batch-add this block's masks to the separable kernel structure.
            np.add.at(g, hib, lo_table[lob])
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
