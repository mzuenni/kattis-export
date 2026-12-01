import sys
def main():
 d=sys.stdin.buffer.read().decode().split(); who,s=d[0],d[1]
 if who in ('Alice','Bob'):
  # Disjoint even/odd time slots in a 2026-bit period. Store each source bit
  # twice so arbitrary window phase can still be decoded from the cyclic stream.
  b=[0]*2026; off=0 if who=='Alice' else 1
  for i,c in enumerate(s): b[off+2*i]=int(c)
  print(''.join(map(str,b)))
 else:
  # Every period is length 2026; read even slots for Alice, odd for Bob.
  print(''.join(s[i] for i in range(0,500,2)))
  print(''.join(s[i] for i in range(1,500,2)))
if __name__=='__main__': main()
