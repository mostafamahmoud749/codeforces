#include <bits/stdc++.h>
#define ll long long
using namespace std;


int n;
vector<ll> flat;
vector<int> tin,tout;
vector<vector<int>> adj;
vector<vector<int>> res;
int up[100005][18];

int counter = 0;
void dfs(int v,int per,int dpth) {
  tin[v] = counter++;
  flat[tin[v]] = dpth++;
  res[dpth-1].push_back(tin[v]);
  up[v][0] = per;
  for (int j = 1; j < 18; j++) up[v][j] = up[up[v][j-1]][j-1];

  for (auto u:adj[v]) {
    if (per != u) dfs(u,v,dpth);
  }

  tout[v] = counter - 1;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int  q;
    cin >> n;
    res.resize(n+1);

    adj.resize(n+1);

    vector<int> root;
    for (int v = 1; v <= n; v++) {
      int u;
      cin>> u;
      if (u==0) {
        root.push_back(v);
        continue;
      }
      adj[v].push_back(u);
      adj[u].push_back(v);
    };

    cin>> q;

    tin.resize(n+1);
    tout.resize(n+1);
    flat.resize(n);
    
    for (int r:root) dfs(r,0,0);

    while (q--) {
      int v,p;     
      cin >> v>> p;

      int d = flat[tin[v]];
      int anc = v;
      for (int j = 0; j < 18; j++) if ((p >> j) & 1) anc = up[anc][j];
      if (anc == 0) {
        cout << 0 << ' ';
        continue;
      }
      int l = lower_bound(res[d].begin(), res[d].end(), tin[anc]) - res[d].begin();
      int r = upper_bound(res[d].begin(), res[d].end(), tout[anc]) - res[d].begin();
      cout << (r-l-1) << ' ';
    }
    return 0;
}