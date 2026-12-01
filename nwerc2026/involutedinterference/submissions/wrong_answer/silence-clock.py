# A shared silence reveals one bit of the time index for each sender.
# Six ticks per bit can leave cells with no silence. Try to repair them with parity.
import random

WIDTH = 6
CELLS = 336
PERIOD = WIDTH * CELLS
MARK = "1101001110010001"
DATA = 256
PARITY = 64

rng = random.Random(2026)
columns = [rng.getrandbits(PARITY) for _ in range(DATA)]
columns += [1 << i for i in range(PARITY)]


def encode(message, clock):
    data = (message + "1").ljust(DATA, "0")
    checksum = 0
    for bit, column in zip(data, columns):
        if bit == "1":
            checksum ^= column
    parity = "".join(str((checksum >> i) & 1) for i in range(PARITY))
    frame = MARK + data + parity
    return "".join(str(int(frame[t // WIDTH]) ^ ((t // clock) % 2)) for t in range(PERIOD))


def recover(bits):
    unknown = [i for i, bit in enumerate(bits) if bit == "?"]
    if len(unknown) > PARITY:
        return

    # Gaussian elimination over GF(2). Keep the combination of missing bits
    # that produces each pivot, so the checksum can be solved by substitution.
    basis = {}
    for j, i in enumerate(unknown):
        value, combination = columns[i], 1 << j
        while value:
            pivot = value.bit_length() - 1
            if pivot not in basis:
                basis[pivot] = value, combination
                break
            other, mask = basis[pivot]
            value ^= other
            combination ^= mask
        if not value:
            return

    syndrome = 0
    for bit, column in zip(bits, columns):
        if bit == "1":
            syndrome ^= column
    assignment = 0
    while syndrome:
        pivot = syndrome.bit_length() - 1
        if pivot not in basis:
            return
        value, mask = basis[pivot]
        syndrome ^= value
        assignment ^= mask
    for j, i in enumerate(unknown):
        bits[i] = str((assignment >> j) & 1)

    data = "".join(bits[:DATA]).rstrip("0")
    if 2 <= len(data) <= 251:
        return data[:-1]


def decode(signal, clock):
    for start in range(WIDTH):
        for phase in range(2 * clock):
            cells = ["?"] * CELLS
            for t, bit in enumerate(signal[:PERIOD]):
                if bit == "0":
                    i = ((t - start) % PERIOD) // WIDTH
                    observed = str(((t + phase) // clock) % 2)
                    if cells[i] not in ("?", observed):
                        break
                    cells[i] = observed
            else:
                ring = cells + cells
                for k in range(CELLS):
                    if all(ring[k + j] in ("?", c) for j, c in enumerate(MARK)):
                        msg = recover(ring[k + len(MARK):k + CELLS])
                        if msg is not None:
                            return msg
    return "0"


role, s = input(), input()
if role == "Carol":
    print(decode(s, 1))
    print(decode(s, 2))
else:
    print(encode(s, 1 if role == "Alice" else 2))
