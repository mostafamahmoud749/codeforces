import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

sys.stdin = open("portals.in", "r")

for _ in  range(II()):
  n=II()
  a=input()

  s=-1
  e=-1
  

  for i in range(n):
    if a[i]=="s": s=i
    if a[i]=="e": e=i



  # print((s-1>=0 and a[s-1]=="o"))
  # print((s+1<n and a[s+1])=="o")

  # print((e-1>=0 and a[e-1]=="o"))
  # print((e+1<n and a[e+1]=="o"))
  if (((s-1>=0 and a[s-1]=="#") and (s+1<n and a[s+1]=="#")) or  ((e-1>=0 and a[e-1]=="#") and (e+1<n and a[e+1]=="#"))):
    print('0')
    continue

  if (abs(e-s)<=1 or (((s-1>=0 and a[s-1]=="o") or (s+1<n and a[s+1]=="o")) and  ((e-1>=0 and a[e-1]=="o") or (e+1<n and a[e+1]=="o")))): 
    print("-1") 
    continue

  ebortall=False
  ebortalr=False

  for i in range(e,n):
    if a[i]=="#" or a[i]=="s":
      break
    elif a[i]=="o":
      ebortalr=True
      break

  for i in range(e,-1,-1):
    if a[i]=="#" or a[i]=="s":
      break
    elif a[i]=="o":
      ebortall=True
      break

  sbortall=False
  sbortalr=False
  
  for i in range(s,n):
    if a[i]=="#" or a[i]=="e":
      break
    elif a[i]=="o":
      sbortalr=True
      break
  
  for i in range(s,-1,-1):
    if a[i]=="#" or a[i]=="e":
      break
    elif a[i]=="o":
      sbortall=True
      break

  
  cs=min(s,e)
  ce=max(s,e)
  st=True
  for i in range(cs,ce+1):
    if a[i]=="#":
      st=False
      break

  stc= 0
  if (sbortall or (st and e<s)): stc+= 10 if (s-1>=0 and a[s-1]=="o") else 1
  if (sbortalr or (st and s<e)): stc+= 10 if (s+1<n and a[s+1]=="o") else 1
  etc=0
  if (ebortall or (st and s<e)): etc+= 10 if (e-1>=0 and a[e-1]=="o") else 1
  if (ebortalr or (st and e<s)): etc+= 10 if (e+1<n and a[e+1]=="o") else 1

  res= min(stc,etc)


  print(res)

