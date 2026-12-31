#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int LOG = 20; 
const ll NEUTRAL = 0; 


vector<vector<int>> adj;
vector<vector<int>> up;
vector<int> depth;

void dfs(int v, int p) {
    up[0][v] = p;
    for (int k = 1; k < LOG; k++) {
        up[k][v] = up[k - 1][up[k - 1][v]];
    }
    for (int u : adj[v]) {
        if (u != p) {
            depth[u] = depth[v] + 1;
            dfs(u, v);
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

int dist(int u, int v) {
    return depth[u] + depth[v] - 2 * depth[lca(u, v)];
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q, root = 1;
    cin >> n >> q;

    up.assign(LOG, vector<int>(n + 1, 0));
    depth.assign(n + 1, 0);
    adj.assign(n + 1, {});

    for (int i=2; i<=n ; i++) {
        int v;
      cin >>v;
      adj[v].push_back(i);
      adj[i].push_back(v);
    }

    dfs(root,0);

    while (q--) {
      int a,b,c,x,res;
      cin >> a >> b >> c;
      
      x = lca(a,b)^lca(a,c)^lca(b,c);

      res = max({dist(a,x),dist(b,x),dist(x,c)});

      cout << res+1 << "\n";

    }

    
    return 0;
}
