#include <bits/stdc++.h>
#define ll long long
using namespace std;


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