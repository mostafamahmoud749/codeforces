import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))
sys.stdin = open("hamming.in", "r")


for _ in range(II()):
  n= II()
  a=input()
  b=input()


  print(min(a.count("1"),b.count("0"))+min(a.count("0"),b.count("1")))

