import hashlib
import hashlib

def h(m):
    return ''.join(f'{byte:08b}' for byte in hashlib.sha256(m.encode()).digest())[:30]

pattern = ["??00", "?0?0"]

name = input()
s = input()
if name in ("Alice", "Bob"):
    i = int(name == "Bob")
    msg = f"{len(s):08b}{i}{s}{h(s)}" + "0" * 500
    print("".join(pattern[i].replace("?", c) for c in msg[:500]))
else:
    ans = ["", ""]
    for j in range(4):
        t = 2*s[j::4][:500]
        for i in range(len(t)//2):
            l = int(t[i:i+8], 2)
            if h(t[i+9:i+9+l]) == t[i+9+l:i+39+l]:
                ans[int(t[i+8])] = t[i+9:i+9+l]
    print('\n'.join(ans))
