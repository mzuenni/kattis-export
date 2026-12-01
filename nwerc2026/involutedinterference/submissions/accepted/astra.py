who = input().strip()
s = input().strip()
if who != "Carol":
    data = f"{len(s):08b}" + s.ljust(250, "0")
    out = "1100" + "".join("0" + c for c in data)
    print(out.ljust(521 if who == "Alice" else 522, "0"))
else:
    for period in (521, 522):
        a = "".join(
            "1" if all(s[j] == "1" for j in range(i, len(s), period)) else "0"
            for i in range(period)
        )
        pos = (a + a).find("11")
        a = (a + a)[pos : pos + period]
        data = a[5:520:2]
        length = int(data[:8], 2)
        print(data[8 : 8 + length])
