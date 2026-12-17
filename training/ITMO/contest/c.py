import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))

for _ in range(II()):
  n=II()
  r=LII()
  c=LII()

  # min(r[0]+c[n-1],r[n-1]+c[0],(r[0]+min(c))+(r[n-1]+min(c)),(c[0]+min(r))+(c[n-1]+min(r)),r[0]+min(c))
  res=min(r[0]+c[n-1],r[n-1]+c[0],r[0]+min(c)+r[n-1],c[0]+min(r)+c[n-1],sum(r),sum(c))
  print(res)

  # print(res)
  
  # cost = [[-1] * n for _ in range(n)]

  # for i in range(n):
  #   for j in range(n):
  #     cost[i][j] = r[i] + c[j]

  # mnfr=min(cost[0])
  # mnlr=min(cost[n-1])

  # mnfc=float('inf')
  # mnlc=float('inf')

  # for i in range(n):
  #   mnfc=min(mnfc,cost[i][0])

  # for i in range(n):
  #   mnlc=min(mnlc,cost[i][n-1])

  # res=min(cost[0][n-1],cost[n-1][0],mnfr+mnlr,mnfc+mnlc)

  # print(res)