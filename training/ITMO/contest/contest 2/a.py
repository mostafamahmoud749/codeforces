import sys
input = lambda: sys.stdin.readline().rstrip()  
II = lambda: int(input())
LII = lambda: list(map(int, input().split()))


a = II()
b = II()

print("YES") if a<b else print("NO")