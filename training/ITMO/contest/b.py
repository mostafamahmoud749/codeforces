import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))


for _ in range(II()):
  n=II()
  a=sum(LII())

  print("YES" if a%2!=0 else "NO")