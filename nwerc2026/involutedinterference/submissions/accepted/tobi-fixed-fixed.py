import hashlib

salt = "something something"

def h(m):
    return ''.join(f'{byte:08b}' for byte in hashlib.sha256((salt+m).encode()).digest())[:30]

pattern = ["??00", "?0?0"]

name = input()
s = input()
if name in ("Alice", "Bob"):
    i = int(name == "Bob")
    msg = f"{len(s):08b}{i}{h(str(i)+s)}{s}" + "0" * 500
    print("".join(pattern[i].replace("?", c) for c in msg[:500]))
else:
    ans = ["", ""]
    for j in range(4):
        t = 2*s[j::4][:500]
        for i in range(len(t)//2):
            l = int(t[i:i+8], 2)
            if h(t[i+8] + t[i+39:i+39+l]) == t[i+9:i+39]:
                ans[int(t[i+8])] = t[i+39:i+l+39]
    print('\n'.join(ans))
