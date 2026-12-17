import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))


for _ in range(II()):
  a,b=LII()

  asep=[]
  bsep=[]

  stra=str(a)
  strb=str(b)

  lna=len(stra)
  enda = 0 if stra[0] != "-" else 1

  lnb=len(strb)
  endb = 0 if strb[0] != "-" else 1


  for i in range(lna-1,enda,-1):
    if stra[i] != "0":
      if stra[0] =="-":
        a=-a
        asep.append(-(a%int("1"+("0"*i))-a%int("1"+("0"*(i-1)))))
        a=-a
      else:
        asep.append(a%int("1"+("0"*i))-a%int("1"+("0"*(i-1))))

  if stra[0]=="-":
      a=-a
      asep.append(-(a%int("1"+("0"*(i-0)))-a%int("1"+("0"*(i-1)))))
  else:
    asep.append(a%int("1"+("0"*i))-a%int("1"+("0"*(i-1))))

  for i in range(lnb-1,endb,-1):
    if strb[i] != "0":
      if strb[0] =="-":
        b=-b
        bsep.append(-(b%int("1"+("0"*i))-b%int("1"+("0"*(i-1)))))
        b=-b
      else:
        bsep.append(b%int("1"+("0"*i))-b%int("1"+("0"*(i-1))))

  if strb[0]=="-":
    b=-b
    bsep.append(-(b%int("1"+("0"*(lnb-1)))-b%int("1"+("0"*(lnb-2)))))
  else:
    bsep.append(b%int("1"+("0"*lnb))-b%int("1"+("0"*(lnb-1))))

  res=[]
  for i in range(len(asep)):
    for j in range(len(bsep)):
      res.append(str(asep[i])+" x "+str(bsep[j]))
      res.append(" + ")

  # print(asep)
  # print(bsep)

  print("".join(res[:-1]))