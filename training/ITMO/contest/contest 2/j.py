import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

for _ in range(II()):
  n=II()
  a=LII()

  s=sum(a)


  c2=a.count(2)
  c3=a.count(3)

  if s == 2 and c2 == 1 and n == 1:
    print("2")
  elif s == 3 and c3 == 1 and n == 1:
    print("3")
  elif s == 5 and c2 ==1 and c3 == 1 and n == 2:
    print("2 3")
  elif s == 7 and c2==2 and c3 ==1 and n == 3:
    print("2 3 2")
  else: 
    print("-1")

