#!/usr/bin/env python3

n, m, k = map(int, input().split())
lines = []
for i in range(m):
    j = 0
    line = list(map(int, input().split()))[1:]
    line = line + line[-2:0:-1]
    todo_pos = {i: stop for i, stop in enumerate(line)}
    while todo_pos:
        line_set = set()
        curr_i = next(iter(todo_pos))
        curr_stop = todo_pos.pop(curr_i)
        while True:
            line_set.add(curr_stop)
            curr_i = (curr_i + k) % len(line)
            if curr_i not in todo_pos: break
            curr_stop = todo_pos.pop(curr_i)
        lines.append((line_set, (i, j)))  # Using pairs as line ID is not the most efficient.
        j += 1

station_to_line = [set() for _ in range(n + 1)]
for line, line_id in lines:
    for s in line:
        station_to_line[s].add(line_id)
line_to_station = {line_id: set(line) for line, line_id in lines}

q = [1]
seen_station = set()
seen_line = set()
path = []
while q:
    nq = []
    for curr in q:
        seen_station.add(curr)
        for line_id in station_to_line[curr]:
            if line_id in seen_line: continue
            seen_line.add(line_id)
            for station in line_to_station[line_id]:
                if station == n: exit(print("possible"))
                if station in seen_station: continue
                nq.append(station)
                seen_station.add(station)
    q = nq
print("impossible")
