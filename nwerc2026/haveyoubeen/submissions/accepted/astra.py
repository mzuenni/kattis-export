s = input().strip()
print(len({i - "NWERC".index(c) for i, c in enumerate(s)}))
