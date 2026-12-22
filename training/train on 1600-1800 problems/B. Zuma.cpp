#include <bits/stdc++.h>
#define ll long long
using namespace std;

vector<int> a;
vector<vector<ll>> db(505,vector<ll>(505,-1));

ll solve(int l,int r) {
  if (l==r) return 1;
  if (l>r) return 0;
  if (db[l][r] != -1) return db[l][r];

  ll res = 1 + solve(l+1,r);
  
  for (int i=l+1; i<=r; i++) {
    if (a[i] == a[l]) {
      if (i == l+1) {
        res = min(res,1 + solve(l+2,r));
      } else {
        res = min(res,solve(l+1,i-1)+solve(i+1,r));
      }
    }
  }

  return db[l][r] = res;
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int n;
    cin>> n;

    a.resize(n);

    for (int i=0; i<n; i++) cin>> a[i];

    cout<< solve(0,n-1);

    return 0;
}