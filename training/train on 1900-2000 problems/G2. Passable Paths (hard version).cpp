#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int LOG = 20;
const ll NEUTRAL = 0; 


vector<vector<int>> adj;          
vector<vector<int>> up;   
vector<int> depth;


int n,counter = 0;
vector<int> tin,tout;

void dfs(int v, int p) {
    tin[v] = counter++;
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

    tout[v] = counter - 1;
}

bool is_ancestor(int u, int v) {
    return tin[u] <= tin[v] && tout[v] <= tout[u];
}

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

    int q;
    cin >> n;

    up.assign(LOG, vector<int>(n + 1, 0));
    depth.assign(n + 1, 0);

    adj.resize(n+1);

    for (int i=0; i<n-1 ;i++) {
      int v,u;
      cin >> v >>u;
      adj[u].push_back(v);
      adj[v].push_back(u);
    }

    tin.resize(n+1);
    tout.resize(n+1);
    dfs(1,0);

    cin >> q;
    while (q--) {
      int l,mxd=1,scd=1;
      cin >> l;
      vector<int> cur;
      
      for (int i=0; i<l; i++) {
        int v;
        cin >>v;
        cur.push_back(v);
        if (depth[v] > depth[mxd]) mxd=v;
      }

      for (auto v:cur) {
        if (depth[v] > depth[scd] && !is_ancestor(v,mxd)) scd = v; 
      }

      if (scd == 1) {
        cout << "YES" << "\n";
        continue;
      }

      bool st=true;
      int lc = lca(mxd,scd);
      for (auto v:cur) {
        if (!(is_ancestor(lc,v) && (is_ancestor(v,mxd) || is_ancestor(v,scd)))) {st=false;break;}
      }

      cout << (st ? "YES" : "NO") << "\n";
    }

    return 0;
}
