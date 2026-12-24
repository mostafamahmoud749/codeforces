import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

for _ in range(II()):
  n,k=LII()
  a=LII()
  b=LII()

  diff=[-1]*n

  for i in range(n):
    diff[i] = (b[i]-a[i],i)

  diff.sort()

  diff=diff[::-1]

  res=a.copy()

  for i in range(k):
    cur = diff[i]
    res[cur[1]] += cur[0]

  print(*res)