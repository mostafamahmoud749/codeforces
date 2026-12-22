#include <bits/stdc++.h>
#define ll long long
using namespace std;

struct SegTree {
    static constexpr ll NEUTRAL = 0; // 0 for sum, LLONG_MAX for min, LLONG_MIN for max
    int n;
    vector<ll> tree;

    ll merge(ll a, ll b) {
        return a + b; // Change operation here
    }

    SegTree(int n) : n(n), tree(4 * n, NEUTRAL) {}

    SegTree(const vector<ll>& a) : n((int)a.size()), tree(4 * n, NEUTRAL) {
        if (n > 0) build(a, 1, 0, n - 1);
    }

    void build(const vector<ll>& a, int node, int l, int r) {
        if (l == r) {
            tree[node] = a[l];
            return;
        }
        int mid = (l + r) / 2;
        build(a, 2 * node, l, mid);
        build(a, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int node, int l, int r, int idx, ll val) {
        if (l == r) {
            tree[node] = val;
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid)
            update(2 * node, l, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, r, idx, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    ll query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return NEUTRAL;       // Completely outside
        if (ql <= l && r <= qr) return tree[node];  // Completely inside
        int mid = (l + r) / 2;
        ll left_res = query(2 * node, l, mid, ql, qr);
        ll right_res = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left_res, right_res);
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    void update(int idx, ll val) { update(1, 0, n - 1, idx, val); }
    ll query(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }
};

int n;
vector<ll> a,flat;
vector<int> tin,tout;
vector<vector<int>> adj;

int counter = 0;
void dfs(int v,int per) {
  tin[v] = counter++;
  flat[tin[v]] = a[v];
  
  for (auto u:adj[v]) {
    if (per != u) dfs(u,v);
  }

  tout[v] = counter - 1;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int  q;
    cin >> n >> q;
    a.resize(n+1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    adj.resize(n+1);
    for (int i=0; i<n-1; i++) {
      int v,u;
      cin>>v >> u;

      adj[v].push_back(u);
      adj[u].push_back(v);
    }

    tin.resize(n+1);
    tout.resize(n+1);
    flat.resize(n);
    dfs(1,0);
    SegTree st(flat);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int idx; ll val;
            cin >> idx >> val;      
            st.update(tin[idx], val);
        } else {
            int s;     
            cin >> s;
            cout << st.query(tin[s], tout[s]) << '\n';
        }
    }
    return 0;
}