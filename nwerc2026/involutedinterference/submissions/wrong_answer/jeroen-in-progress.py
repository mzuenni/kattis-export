X = 250
Y = 2024
player = input()
if player=="Alice":
    a = input()
    v = '1' + (X-len(a))*'0'+ '1' + a
    v = ''.join(x+'0'+x+'0' for x in v)
    v = (Y-len(v))*'0'+v
    print(v)
elif player=="Bob":
    a = input()
    v = '1' + (X-len(a))*'0'+ '1' + a
    v = ''.join(x*2+'00' for x in v)
    v = (Y-len(v))*'0'+v
    print(v)
else:
    assert(player=="Carol")
    s = input()
    