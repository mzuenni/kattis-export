CELLS = 272
MARKER = "101100110111"
MASKS = {"Alice": "101", "Bob": "110"}
WIDTH = 3


def encode(message, mask):
    frame = (MARKER + f"{len(message):08b}" + message).ljust(CELLS, "0")
    return "".join(mask if bit == "1" else "000" for bit in frame)


def read_frame(frame):
    ring = frame + frame
    start = ring.find(MARKER)
    while 0 <= start < CELLS:
        header = start + len(MARKER)
        payload = header + 8
        length = int(ring[header:payload], 2)
        end = payload + length
        if 1 <= length <= 250 and "1" not in ring[end:start + CELLS]:
            return ring[payload:end]
        start = ring.find(MARKER, start + 1)
    return None


def active_lanes(mask, phase):
    return {t for t in range(WIDTH) if mask[(t + phase) % WIDTH] == "1"}


def reconstruct(frame, mask, phase, lane):
    # The bit at tick 'lane' was read into frame[0]. Account for a cell
    # boundary between that tick and the start of the observed signal.
    first_cell = (lane + phase) // WIDTH
    wave = []
    for tick in range(CELLS * WIDTH):
        cell, slot = divmod(tick + phase, WIDTH)
        bit = frame[(cell - first_cell) % CELLS] if mask[slot] == "1" else "0"
        wave.append(bit)
    return wave


def decode(trace):
    for a in range(WIDTH):
        alice_lanes = active_lanes(MASKS["Alice"], a)
        for b in range(WIDTH):
            bob_lanes = active_lanes(MASKS["Bob"], b)
            if alice_lanes == bob_lanes:
                continue
            # A lane used by just one sender reveals that sender's entire frame.
            alice_lane, = alice_lanes - bob_lanes
            bob_lane, = bob_lanes - alice_lanes
            alice_frame = trace[alice_lane::WIDTH]
            bob_frame = trace[bob_lane::WIDTH]
            alice = read_frame(alice_frame)
            bob = read_frame(bob_frame)
            if alice is None or bob is None:
                continue
            alice_wave = reconstruct(alice_frame, MASKS["Alice"], a, alice_lane)
            bob_wave = reconstruct(bob_frame, MASKS["Bob"], b, bob_lane)
            if all(max(x, y) == bit for x, y, bit in zip(alice_wave, bob_wave, trace)):
                return alice, bob
    return "0", "0"


role, signal = input(), input()
if role == "Carol":
    print(*decode(signal[:CELLS * WIDTH]), sep="\n")
else:
    print(encode(signal, MASKS[role]))
