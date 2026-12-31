#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int LOG = 20; // 20 for k <= 1e6, 30 for k <= 1e9, 60 for k <= 1e18
const ll NEUTRAL = 0; // 0 for sum/xor/gcd, LLONG_MAX for min, LLONG_MIN for max

ll merge(ll a, ll b) {
    return a + b; // Change operation here (min, max, gcd, ^, etc.)
}

vector<vector<int>> adj;            // for unweighted tree
vector<vector<pair<int, ll>>> wadj; // for weighted tree
vector<vector<int>> up;    // up[k][v]   = 2^k-th ancestor of v (0 if none)
vector<vector<ll>> cost;   // cost[k][v] = merged edge weights from v up to up[k][v]
vector<int> depth;

// Way 1a: Unweighted DFS (when input is tree edges — builds up & depth)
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

// Way 1b: Weighted DFS (when input is weighted tree edges — builds up, cost & depth)
void dfs(int v, int p, ll w) {
    up[0][v] = p;
    cost[0][v] = w;
    for (int k = 1; k < LOG; k++) {
        up[k][v] = up[k - 1][up[k - 1][v]];
        cost[k][v] = merge(cost[k - 1][v], cost[k - 1][up[k - 1][v]]);
    }
    for (auto [u, wt] : wadj[v]) {
        if (u != p) {
            depth[u] = depth[v] + 1;
            dfs(u, v, wt);
        }
    }
}

// Way 2: Iterative (when up[0][i] & cost[0][i] are already known — works for ANY numbering)
void build(int n) {
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
            cost[k][i] = merge(cost[k - 1][i], cost[k - 1][up[k - 1][i]]);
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

// Query: lowest common ancestor of u and v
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

// Query: merged edge weights on path between u and v (via LCA)
ll getCost(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    ll ans = NEUTRAL;

    int diff = depth[u] - depth[v];
    for (int k = 0; k < LOG; k++) {
        if ((diff >> k) & 1) {
            ans = merge(ans, cost[k][u]);
            u = up[k][u];
        }
    }
    if (u == v) return ans;

    for (int k = LOG - 1; k >= 0; k--) {
        if (up[k][u] != up[k][v]) {
            ans = merge(ans, cost[k][u]);
            ans = merge(ans, cost[k][v]);
            u = up[k][u];
            v = up[k][v];
        }
    }
    ans = merge(ans, cost[0][u]);
    ans = merge(ans, cost[0][v]);
    return ans;
}

int dist(int u, int v) {
    return depth[u] + depth[v] - 2 * depth[lca(u, v)];
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    up.assign(LOG, vector<int>(n + 1, 0));
    cost.assign(LOG, vector<ll>(n + 1, NEUTRAL));
    depth.assign(n + 1, 0);

    // --- Way 1a: unweighted tree edges + DFS ---
    // adj.assign(n + 1, {});
    // for (int i = 0; i < n - 1; i++) {
    //     int u, v;
    //     cin >> u >> v;
    //     adj[u].push_back(v);
    //     adj[v].push_back(u);
    // }
    // dfs(1, 0);

    // --- Way 1b: weighted tree edges + DFS ---
    wadj.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        wadj[u].push_back({v, w});
        wadj[v].push_back({u, w});
    }
    dfs(1, 0, NEUTRAL);

    // --- Way 2: parent/next array ---
    // for (int i = 1; i <= n; i++) cin >> up[0][i] >> cost[0][i];
    // build(n);

    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << getCost(u, v) << '\n';
    }
    return 0;
}
