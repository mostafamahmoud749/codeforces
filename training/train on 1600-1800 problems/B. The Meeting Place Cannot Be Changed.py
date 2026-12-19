import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

def can(mid):
  cl=0
  cr=10**9

  s=True
  for i in range(n):
    l=c[i]-(mid*v[i])
    r=c[i]+(mid*v[i])

    if l>cr or r<cl:
      s=False
      break

    cl=max(l,cl)
    cr=min(cr,r)

  return s


n=II()
c=LII()
v=LII()

lt=0
rt=10**9

for _ in range(100):
  mid=lt+(rt-lt)/2
  if can(mid):
    rt=mid
  else:
    lt=mid

print(rt)