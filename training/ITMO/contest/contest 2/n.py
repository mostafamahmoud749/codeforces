import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))


for _ in range(II()):
  a=LII()
  b=LII()

  if a[0] == 1:
    a1=a[1]
    a2=180-(90+a1)
  else:
    a2=a[1]
    a1=180-(90+a2)

  x=a2

  if b[0] == 3:
    a3=b[1]
    a4=180-(x+a3)
  else:
    a4=b[1]
    a3=180-(x+a4)

  if a1 > 0 and a2>0 and a3>0 and a4>0:
    print(a1,a2,a3,a4)
  else:
    print(-1) 
