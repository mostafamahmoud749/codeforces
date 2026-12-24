import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

for _ in range(II()):
  n,k=LII()
  a=LII()

  sa = a.copy()
  sa.sort()

  for j in range(k):
    b=[]
    for i in range(j,n,k):
      b.append(a[i])
      # print(i)

    b.sort()
    c=0
    for i in range(j,n,k):
      a[i] = b[c]
      c+=1
    # print(a)

  print("YES") if a == sa else print("NO")
  