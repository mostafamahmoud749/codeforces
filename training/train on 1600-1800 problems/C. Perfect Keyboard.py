import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))
from collections import deque

for _ in range(II()):
  s=input()

  adj=[set() for _ in range(26)]

  for i in range(1,len(s)):
    adj[ord(s[i]) - 97].add(ord(s[i-1]) - 97)
    adj[ord(s[i-1]) - 97].add(ord(s[i]) - 97)

  stat=True
  for i in range(26):
    if len(adj[i]) > 2:
      stat=False
  
  if not stat:
    print("NO")
    continue

  visited=[False]*26

  res=[]
  for i in range(26):
    if not visited[i] and len(adj[i])<=1:
      q=deque([i])
      visited[i]=True

      while q:
        v=q.popleft()
        res.append(chr(v+97))
        for u in adj[v]:
          if not visited[u]:
            q.append(u)
            visited[u]=True

  if len(res)<26:
    print("NO")
    continue
  
  print("YES")
  print(''.join(res))
