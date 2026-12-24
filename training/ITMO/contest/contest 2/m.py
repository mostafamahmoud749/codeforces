import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

for _ in range(II()):
  n=II()
  a=LII()

  sa = a.copy()
  sa.sort()

  c=0
  for i in range(n):
    if sa[i] != a[i]:
      c+=1

  print("YES") if c%2==0 else print("NO")