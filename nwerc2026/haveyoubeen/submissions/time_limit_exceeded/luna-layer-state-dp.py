import sys

def main():
    s = sys.stdin.readline().strip()
    n = len(s)
    pat = 'NWERC'

    # A state is the bottom-to-top order of stickers still covering the
    # current position, stored by their start offsets from that position.
    # Stickers that no longer overlap future positions can be forgotten.
    dp = {(): 0}
    for i, ch in enumerate(s):
        ndp = {}
        for active, cost in dp.items():
            choices = []
            # Existing layers remain in their global order.
            if active:
                choices.append((active, cost))
            # Start a new sticker here, inserting it at any height in the
            # current stack. The minimum solution never needs duplicate starts.
            if i + 4 < n:
                for ins in range(len(active) + 1):
                    a = active[:ins] + (i,) + active[ins:]
                    choices.append((a, cost + 1))
            elif i == 0:
                continue

            for layers, newcost in choices:
                if not layers:
                    continue
                top = layers[-1]
                offset = i - top
                if 0 <= offset < 5 and pat[offset] == ch:
                    # Discard stickers ending at i; they cannot affect later
                    # positions. Relative order among the rest is preserved.
                    nxt = tuple(x for x in layers if x + 4 > i)
                    if newcost < ndp.get(nxt, 10**9):
                        ndp[nxt] = newcost
        dp = ndp
    print(min(dp.values()) if dp else -1)

if __name__ == '__main__':
    main()
