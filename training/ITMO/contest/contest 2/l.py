import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))


n=II()
a=[]

ln=float('inf')
for _ in range(n):
  x=input()
  a.append(x)
  ln=min(ln,len(x))

res=[]
# print(len(a[0]))

for j in range(ln):
  c=a[0][len(a[0])-j-1]
  # print(c)
  s=True
  for i in range(n):
    cur = len(a[i])-j-1
    if a[i][cur] != c:
      # print(a[i][cur])
      s=False
      break

  if not s:
    break

  res.append(c)

if len(res) > 0:
  print("YES")
  print(''.join(res[::-1]))
else:
  print("NO")


