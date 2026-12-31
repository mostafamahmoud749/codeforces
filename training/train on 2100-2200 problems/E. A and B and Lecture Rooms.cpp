#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int LOG = 30; 
const ll NEUTRAL = 0; 


vector<vector<int>> adj;
vector<vector<int>> up;
vector<int> depth;
vector<int> sz;

void dfs(int v, int p) {
    up[0][v] = p;
    sz[v] = 1;
    for (int k = 1; k < LOG; k++) {
        up[k][v] = up[k - 1][up[k - 1][v]];
    }
    for (int u : adj[v]) {
        if (u != p) {
            depth[u] = depth[v] + 1;
            dfs(u, v);
            sz[v] += sz[u];
        }
    }
}

// Query: jump k steps from node v
int jump(int v, ll k) {
    for (int i = 0; i < LOG; i++) {
        if ((k >> i) & 1) {
            v = up[i][v];
        }
    }
    return v;
}

int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    u = jump(u, depth[u] - depth[v]);
    if (u == v) return u;

    for (int k = LOG - 1; k >= 0; k--) {
        if (up[k][u] != up[k][v]) {
            u = up[k][u];
            v = up[k][v];
        }
    }
    return up[0][u];
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q, root = 1;
    cin >> n;

    up.assign(LOG, vector<int>(n + 1, 0));
    depth.assign(n + 1, 0);
    adj.assign(n + 1, {});
    sz.resize(n+1,0);

    for (int i=1; i<n ; i++) {
      int v,u;
      cin >>v>>u;
      if (i==1) root = v;
      adj[v].push_back(u);
      adj[u].push_back(v);
    }

    dfs(root,0);
    cin >> q;

    while (q--) {
      int v,u,p,d;
      cin >> v >> u;
      p = lca(v,u);

      d = depth[v]+depth[u] -(2*depth[p]);
      if (d%2) { 
        cout << 0 << "\n";
        continue;
      }
        
      if (depth[v] != depth[u]) {
        if (depth[v] < depth[u]) swap(v, u); 
        cout << sz[jump(v,d/2)] - sz[jump(v,(d/2)-1)] << "\n";
      } else {
        cout << n - (sz[jump(v,(d/2)-1)] + sz[jump(u,(d/2)-1)]) << "\n";
      }
    }

    
    return 0;
}
