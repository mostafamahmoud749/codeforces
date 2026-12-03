import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

sys.stdin = open("hello.in", "r")

n=II()

for _ in range(n):
  a=LII()

  newa=a.copy()
  newa.sort()

  

  print("yes") if (a[0:4]==newa[0:4]) else print("no")

  