#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int LOG = 20; // 20 for k <= 1e6, 30 for k <= 1e9, 60 for k <= 1e18

vector<vector<int>> adj;
vector<vector<int>> up; // up[k][v] = 2^k-th ancestor of v (0 if none)

// Way 1: DFS (when input is tree edges — builds up[k][v] on the fly)
void dfs(int v, int p) {
    up[0][v] = p;
    for (int k = 1; k < LOG; k++) {
        up[k][v] = up[k - 1][up[k - 1][v]];
    }
    for (int u : adj[v]) {
        if (u != p) {
            dfs(u, v);
        }
    }
}

// Way 2: Iterative (when up[0][i] is already known — works for ANY numbering)
void build(int n) {
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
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

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    up.assign(LOG, vector<int>(n + 1, 0));

    // --- Way 1: tree edges + DFS ---
    adj.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(1, 0);

    // --- Way 2: parent/next array ---
    // for (int i = 1; i <= n; i++) cin >> up[0][i];
    // build(n);

    while (q--) {
        int v;
        ll k;
        cin >> v >> k;
        cout << jump(v, k) << '\n';
    }
    return 0;
}
