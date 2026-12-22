import sys
from collections import deque
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

for _ in range(II()):
  n=II()
  a=LII()
  if a[0]==max(a) or a[-1]==max(a):
    print(max(a)-1)
    continue
  print(max(a)-2)