import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

for _ in range(II()):
  ang=II()
  s=False
  res=0
  for i in range(3,361):
    total=(i-2)*180
    baseang=total/i
    res=i

    for m in range(0,i):
      cang=baseang*m
      if cang == ang:
        s=True
        break
    if s:
      break
  print(i)