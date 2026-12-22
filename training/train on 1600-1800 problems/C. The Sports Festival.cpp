#include <bits/stdc++.h>
#define ll long long
using namespace std;

vector<int> a;
vector<vector<ll>> db(2005,vector<ll>(2005,-1));

ll solve(int l,int r) {
  if (l==r) return 0;
  if (db[l][r] != -1) return db[l][r];

  ll ch1 = solve(l+1,r);
  ll ch2 = solve(l,r-1);

  return db[l][r] = (a[r]-a[l]) + min(ch1,ch2);
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int n;
    cin>> n;

    a.resize(n);

    for (int i=0; i<n; i++) cin>> a[i];

    sort(a.begin(),a.end());

    cout<< solve(0,n-1);

    return 0;
}