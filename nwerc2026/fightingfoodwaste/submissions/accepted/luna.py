import sys
import heapq


def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, k = data[0], data[1]
    # Earliest-deadline-first ordering is optimal: dishes with shorter shelf
    # life must be eaten no later than longer-lived dishes.
    dishes = sorted(data[2:])

    need = [0] * (n + 1)
    slack = [0] * (n + 1)
    prefix_need = [0] * (n + 1)
    for day, life in enumerate(dishes, 1):
        q = max(0, 2 * (day - life))
        if q > day:
            print('impossible')
            return
        need[day] = q
        slack[day] = day - q
        prefix_need[day] = prefix_need[day - 1] + q

    # Hall's condition for the bipartite graph whose left jobs are individual
    # refrigerator-days and whose day-neighborhood for a dish eaten on day t
    # is {1,...,t}, with at most one slot per dish per day and k total/day.
    # For any subset with at least k dishes, its capacity is the sum of the
    # k largest deadlines. The worst subset for fixed k largest deadlines
    # includes every earlier dish. Thus for every i with k-1 later dishes:
    # prefix_need[i-1] <= slack[i] + (k-1) smallest later slacks.
    if k < n:
        heap = []  # negative values: retain the k-1 smallest suffix slacks
        suffix_sum = 0
        for i in range(n, 0, -1):
            if i <= n - k + 1:
                if len(heap) == k - 1:
                    if prefix_need[i - 1] > slack[i] + suffix_sum:
                        print('impossible')
                        return
                # Add slack[i] for the next earlier position.
            if k > 1:
                heapq.heappush(heap, -slack[i])
                suffix_sum += slack[i]
                if len(heap) > k - 1:
                    suffix_sum += heapq.heappop(heap)  # popped is negative

    print('possible')


if __name__ == '__main__':
    main()
