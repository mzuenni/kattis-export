input()
x = ''.join(input().split())
K = max(8,len(x)+1)
if len(x)==10: x = x[::-1]
def isprime(x):
    if x<=1:
        return False
    
    for i in range(2,10**9):
        if i*i>x: return True
        if x%i==0: return False

def rec(s:str):
    if len(set(s))+K-len(s)<len(x):
        return
    if len(set(s))==len(x) and isprime(int(s)):
        print(s)
        exit()
    if len(s)>K:
        return
    for i in x[::-1]:
        if s=="" and i=="0": continue
        rec(s+i)

rec("")
print("impossible")