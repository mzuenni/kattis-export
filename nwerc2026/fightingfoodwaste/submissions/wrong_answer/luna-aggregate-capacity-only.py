import sys


def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, k = data[0], data[1]
    # Earlier eating days should be assigned to dishes with smaller initial
    # shelf life (earliest-deadline-first).
    dishes = sorted(data[2:])

    fridge_days = 0
    for day, life in enumerate(dishes, 1):
        need = max(0, 2 * (day - life))
        # A dish can be refrigerated at most once per day, and only before it
        # is eaten. The cumulative jobs with deadlines <= day use k slots/day.
        if need > day:
            print('impossible')
            return
        fridge_days += need
        if fridge_days > k * day:
            print('impossible')
            return

    print('possible')


if __name__ == '__main__':
    main()
