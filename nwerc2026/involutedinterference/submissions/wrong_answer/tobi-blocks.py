import hashlib

salt = "something something"

def h(m):
    return ''.join(f'{byte:08b}' for byte in hashlib.sha256((salt+m).encode()).digest())[:30]

K = 289
name = input()
s = input()
if name == "Alice":
    print(f"{len(s):08b}0{h(s)}{s}{'0'*1013}"[:1013])
if name == "Bob":
    bob = f"{len(s):08b}1{h(s)}{s}"
    print(f"{bob}{'0'*146}{bob}{'0'*2026}"[:2026])
if name == "Carol":
    s = s+s
    ans = ["", ""]
    for i in range(len(s)//2):
        l = int(s[i:i+8], 2)
        if h(s[i+39:i+39+l]) == s[i+9:i+39]:
            ans[int(s[i+8])] = s[i+39:i+l+39]
    print('\n'.join(ans))

