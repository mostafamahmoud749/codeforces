import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

for _ in range(II()):
  n,k=LII()
  a=input()

  letc=[0]*26

  for i in range(n):
    letc[ord(a[i])-97]+=1
  # print(letc)
  res=''

  for o in range(k):
    c=-1
    for i in range((n//k)):
      if letc[i]==0:
        break
      if letc[i]>0:
        letc[i]-=1
        c=i
      
    res+=chr(97+c+1)

  print(res)

