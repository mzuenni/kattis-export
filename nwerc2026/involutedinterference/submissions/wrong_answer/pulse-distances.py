# Alice sends single-tick pulses, Bob double-tick pulses. Data are the
# distances between pulses; the long gap after the last pulse marks the wrap.
P = 1013
GRAY = [format(i ^ (i >> 1), "03b") for i in range(8)]


def train(gaps):
    word = "1" + "".join("0" * (d - 1) + "1" for d in gaps)
    return word.ljust(P, "0")


def read_gaps(word, largest):
    pulses = [i for i, bit in enumerate(word) if bit == "1"]
    if len(pulses) < 2:
        return
    gaps = [b - a for a, b in zip(pulses, pulses[1:] + [pulses[0] + P])]
    guards = [i for i, d in enumerate(gaps) if d > largest]
    if len(guards) == 1:
        i = guards[0]
        return gaps[i + 1:] + gaps[:i]


def decode(signal):
    # This assumes Bob's train cannot cover the same tick in both halves.
    alice = "".join(min(signal[i], signal[i + P]) for i in range(P))
    gaps = read_gaps(alice, 4)
    if gaps is None or any(d not in (2, 4) for d in gaps):
        return
    a = "".join("1" if d == 4 else "0" for d in gaps)

    for phase in range(2):
        cells = "".join(min(signal[(2*i + phase) % (2*P)], signal[(2*i + phase + 1) % (2*P)])
                        for i in range(P))
        if any(max(alice[t % P], cells[((t - phase) % (2*P)) // 2]) != signal[t]
               for t in range(2 * P)):
            continue
        gaps = read_gaps(cells, 8)
        if gaps is None:
            continue
        bits = "".join(GRAY[d - 1] for d in gaps).lstrip("0")
        if 2 <= len(bits) <= 251:
            return a, bits[1:]


role, s = input(), input()
if role == "Alice":
    print(train(4 if bit == "1" else 2 for bit in s))
elif role == "Bob":
    bits = "1" + s
    bits = bits.zfill((len(bits) + 2) // 3 * 3)
    cells = train(GRAY.index(bits[i:i + 3]) + 1 for i in range(0, len(bits), 3))
    print("".join(bit * 2 for bit in cells))
else:
    print(*(decode(s) or ("0", "0")), sep="\n")
