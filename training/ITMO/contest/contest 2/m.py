import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

for _ in range(II()):
  n=II()
  a=LII()

  sa = a.copy()
  sa.sort()

  odd={}
  even={}
  for i in range(n):
    if i%2==0:
      if a[i] in even:
        even[a[i]] +=1
      else:
        even[a[i]]=1
    else:
      if a[i] in odd:
        odd[a[i]] +=1
      else:
        odd[a[i]]=1


  sodd={}
  seven={}
  for i in range(n):
    if i%2==0:
      if sa[i] in seven:
        seven[sa[i]] +=1
      else:
        seven[sa[i]]=1
    else:
      if sa[i] in sodd:
        sodd[sa[i]] +=1
      else:
        sodd[sa[i]]=1

  print("YES") if odd==sodd and even==seven else print("NO")

  # c=0
  # for i in range(n):
  #   if sa[i] != a[i]:
  #     c+=1

  # print("YES") if c%2==0 else print("NO")