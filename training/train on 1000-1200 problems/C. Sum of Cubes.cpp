#include <bits/stdc++.h>
#define ll long long
using namespace std;


int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    vector<ll> all;
    
    for (ll i=1; i<=10000; i++) {
      all.push_back((i*i*i));
    }

    int t;
    cin>> t;

    while (t--) {
      ll n;
      cin>> n;

      bool st = false;
      for (ll i=1; i*i*i<n; i++) {
        if (binary_search(all.begin(), all.end(), n - i*i*i)) {
          st = true;
            break;
        }
      }
      cout<<(st? "YES" : "NO") <<"\n";
    }

    return 0;
}