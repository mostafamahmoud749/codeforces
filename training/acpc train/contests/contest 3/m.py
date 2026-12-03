import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))
import math
for _ in range(II()):
  n=II()

  res=0
  cur=n
  while cur>=10:
    spent=cur//10
    cahback=spent
    res+=(spent*10)
    # cur=rem * 10
    cur=cur-(spent*10)+cahback

  res+=cur
  print(res)