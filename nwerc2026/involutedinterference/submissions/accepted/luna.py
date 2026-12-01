import sys

P = 1013
PER = 2 * P
AK = 47
AN = 771


def choose(n, k):
    if k < 0 or k > n:
        return 0
    return __import__('math').comb(n, k)


def unrank_subset(rank, n, k):
    """Colexicographic unranking of a k-subset of range(n)."""
    out = [0] * k
    top = n - 1
    for i in range(k, 0, -1):
        lo, hi = i - 1, top
        while lo < hi:
            mid = (lo + hi + 1) // 2
            if choose(mid, i) <= rank:
                lo = mid
            else:
                hi = mid - 1
        out[i - 1] = lo
        rank -= choose(lo, i)
        top = lo - 1
    return out


def rank_subset(vals):
    return sum(choose(x, i + 1) for i, x in enumerate(vals))


def enc_message(bits):
    return (1 << len(bits)) + int(bits, 2)


def dec_message(num):
    m = num.bit_length() - 1
    if not 1 <= m <= 250:
        raise ValueError
    payload = num - (1 << m)
    if not 0 <= payload < (1 << m):
        raise ValueError
    return format(payload, '0%db' % m)


# GF(256), primitive polynomial x^8+x^4+x^3+x^2+1.
_EXP = [0] * 512
_LOG = [0] * 256
_x = 1
for _i in range(255):
    _EXP[_i] = _x
    _LOG[_x] = _i
    _x <<= 1
    if _x & 0x100:
        _x ^= 0x11D
for _i in range(255, 512):
    _EXP[_i] = _EXP[_i - 255]


def gm(a, b):
    if not a or not b:
        return 0
    return _EXP[_LOG[a] + _LOG[b]]


def gi(a):
    if not a:
        raise ZeroDivisionError
    return _EXP[255 - _LOG[a]]


def eval_poly(coef, x):
    ans = 0
    for c in reversed(coef):
        ans = gm(ans, x) ^ c
    return ans


def rs_encode(payload):
    coef = [(payload >> (8 * (31 - i))) & 255 for i in range(32)]
    return [eval_poly(coef, x) for x in range(81)]


def rs_decode(points):
    # Interpolate a degree-at-most-31 polynomial from 32 distinct evaluations.
    mat = []
    for x, y in points[:32]:
        row = [1]
        for _ in range(31):
            row.append(gm(row[-1], x))
        row.append(y)
        mat.append(row)

    n = 32
    for col in range(n):
        pivot = col
        while pivot < n and mat[pivot][col] == 0:
            pivot += 1
        if pivot == n:
            return None
        mat[col], mat[pivot] = mat[pivot], mat[col]
        inv = gi(mat[col][col])
        for j in range(col, n + 1):
            mat[col][j] = gm(mat[col][j], inv)
        for r in range(n):
            if r != col and mat[r][col]:
                factor = mat[r][col]
                for j in range(col, n + 1):
                    mat[r][j] ^= gm(factor, mat[col][j])
    return [mat[i][n] for i in range(n)]


# 12-bit words without adjacent 1s; 377 available for 256 field elements.
WORDS = []
for v in range(1 << 12):
    s = format(v, '012b')
    if '11' not in s:
        WORDS.append(s)
WORD_ENC = WORDS[:256]
WORD_DEC = {s: i for i, s in enumerate(WORD_ENC)}

DELIM = '001101101101'
BMARK = '1' * 29


def alice_encode(msg):
    num = enc_message(msg)
    rank = num - 2
    ys = unrank_subset(rank, AN, AK)
    out = ['0'] * P
    out[0] = out[1] = '1'
    for i, y in enumerate(ys):
        pos = y + 7 + 5 * i
        out[pos] = '1'
    return ''.join(out)


def bob_encode(msg):
    num = enc_message(msg)
    coefval = num
    vals = rs_encode(coefval)
    body = ''.join(WORD_ENC[v] for v in vals)
    assert len(body) == 972
    active = BMARK + DELIM + body
    assert len(active) == P
    return active + '0' * P


def alice_decode(a):
    starts = [i for i in range(P) if a[i] == '1' and a[(i + 1) % P] == '1']
    if len(starts) != 1:
        raise ValueError
    st = starts[0]
    rot = ''.join(a[(st + i) % P] for i in range(P))
    if rot[:2] != '11':
        raise ValueError
    xs = [i for i in range(7, 1008) if rot[i] == '1']
    if len(xs) != AK:
        raise ValueError
    ys = [x - 7 - 5 * i for i, x in enumerate(xs)]
    if any(ys[i] < 0 or (i and ys[i] <= ys[i-1]) for i in range(len(ys))):
        raise ValueError
    if ys[-1] >= AN:
        raise ValueError
    # Check that the positional gaps encode a valid constrained subset.
    for i in range(1, len(xs)):
        if xs[i] - xs[i - 1] < 6:
            raise ValueError
    if P - xs[-1] < 6 or xs[0] - 1 < 6:
        raise ValueError
    num = rank_subset(ys) + 2
    return dec_message(num)


def bob_decode(s, a):
    n = len(s)
    candidates = []
    for st in range(n):
        if all(s[(st + j) % n] == '1' for j in range(29)):
            candidates.append(st)

    answers = set()
    for st in candidates:
        # Header delimiter, with A's 1s treated as known OR interference.
        ok = True
        for j, bit in enumerate(DELIM, 29):
            t = (st + j) % n
            if a[t % P] == '0' and s[t] != bit:
                ok = False
                break
        if not ok:
            continue

        # B's second half is all zero.
        for j in range(P, PER):
            t = (st + j) % n
            if a[t % P] == '0' and s[t] != '0':
                ok = False
                break
        if not ok:
            continue

        body_start = (st + 41) % n
        points = []
        erased = 0
        for idx in range(81):
            word = []
            masked = False
            for q in range(12):
                t = (body_start + idx * 12 + q) % n
                if a[t % P] == '1':
                    masked = True
                word.append(s[t])
            if masked:
                erased += 1
            else:
                val = WORD_DEC.get(''.join(word))
                if val is None:
                    ok = False
                    break
                points.append((idx, val))
        if not ok or erased > 49 or len(points) < 32:
            continue

        coef = rs_decode(points)
        if coef is None:
            continue
        if any(eval_poly(coef, x) != y for x, y in points):
            continue
        num = 0
        # The encoder stores payload bytes MSB-first in this same coefficient
        # array, and rs_decode returns that array in the same order.
        for c in coef:
            num = (num << 8) | c
        try:
            msg = dec_message(num)
        except ValueError:
            continue

        vals = [eval_poly(coef, x) for x in range(81)]
        body = ''.join(WORD_ENC[v] for v in vals)
        bperiod = BMARK + DELIM + body + '0' * P
        if len(bperiod) != PER:
            continue
        if any(a[t % P] == '0' and s[t] != bperiod[(t - st) % PER] for t in range(n)):
            continue
        answers.add(msg)

    if not answers:
        raise ValueError('no B decode')
    return next(iter(answers))


def main():
    data = sys.stdin.buffer.read().decode().split()
    who, value = data[0], data[1]
    if who == 'Alice':
        print(alice_encode(value))
    elif who == 'Bob':
        print(bob_encode(value))
    else:
        s = value
        # A[i] is the intersection of antipodal B positions.
        a = ''.join('1' if s[i] == '1' and s[i + P] == '1' else '0' for i in range(P))
        print(alice_decode(a))
        print(bob_decode(s, a))


if __name__ == '__main__':
    main()
