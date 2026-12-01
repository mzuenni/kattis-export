RING_SIZE = 300
PERIODS = {"Alice": 641, "Bob": 647}


def rotate(word, start):
    start %= len(word)
    return word[start:] + word[:start]


def pack(ring, period):
    bits = f"{len(ring):09b}" + ring
    logical = "1100" + "".join("0" + bit for bit in bits)
    physical = ["0"] * period
    for i, bit in enumerate(logical):
        physical[6 * i % period] = bit
    return "".join(physical)


def encode(message, period):
    ring = ("1" + message + "1").ljust(RING_SIZE, "0")
    # Transmit a canonical rotation so the outer frame gives no hint about the start.
    return pack(min(rotate(ring, i) for i in range(RING_SIZE)), period)


def decode(signal, period):
    physical = "".join(min(signal[i::period]) for i in range(period))
    logical = "".join(physical[6 * i % period] for i in range(period))
    start = (logical + logical).find("11")
    if start < 0:
        return "0"
    bits = rotate(logical, start)[5::2]
    length = int(bits[:9], 2)
    if 4 + 2 * (9 + length) > period:
        return "0"
    ring = bits[9:9 + length]
    if rotate(pack(ring, period), -6 * start) != physical:
        return "0"

    # Assume the largest gap between consecutive ones is the padding.
    ones = [i for i, bit in enumerate(ring) if bit == "1"]
    if not ones:
        return "0"
    following = ones[1:] + [ones[0] + len(ring)]
    gap, start = max((b - a - 1, b % len(ring)) for a, b in zip(ones, following))
    return rotate(ring, start)[1:len(ring) - gap - 1] or "0"


role, signal = input(), input()
if role == "Carol":
    for sender in ("Alice", "Bob"):
        print(decode(signal, PERIODS[sender]))
else:
    print(encode(signal, PERIODS[role]))
