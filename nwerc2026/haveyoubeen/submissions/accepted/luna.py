import itertools
import sys

def main():
    s = sys.stdin.readline().strip()
    n = len(s)
    pattern = 'NWERC'

    # The active stickers are stored bottom-to-top by age (0 means a sticker
    # starting at this position). At most five stickers overlap one cell.
    states = [()]
    for length in range(1, 5):
        for subset in itertools.permutations(range(1, 5), length):
            states.append(subset)
    sid = {state: i for i, state in enumerate(states)}

    incoming = {ch: [] for ch in pattern}
    for src, state in enumerate(states):
        # Do not place a sticker at this position.
        if state:
            top = state[-1]
            nxt = tuple(age + 1 for age in state if age < 4)
            incoming[pattern[top]].append((src, sid[nxt], 0))

        # Place a new sticker here, inserting it at any layer.
        for at in range(len(state) + 1):
            layers = state[:at] + (0,) + state[at:]
            top = 0 if at == len(state) else state[-1]
            nxt = tuple(age + 1 for age in layers if age < 4)
            incoming[pattern[top]].append((src, sid[nxt], 1))

    inf = n + 1
    dp = [inf] * len(states)
    dp[sid[()]] = 0
    for i, ch in enumerate(s):
        ndp = [inf] * len(states)
        for src, dst, added in incoming[ch]:
            if i == 0 and not added:
                continue
            if added and i + 4 >= n:
                continue
            value = dp[src] + added
            if value < ndp[dst]:
                ndp[dst] = value
        dp = ndp
    print(min(dp))

if __name__ == '__main__':
    main()
