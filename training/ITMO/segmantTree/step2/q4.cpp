#include <bits/stdc++.h>
#define ll long long
using namespace std;

struct SegTree {
    static constexpr ll NEUTRAL = -1e18; // 0 for sum, LLONG_MAX for min, LLONG_MIN for max
    int n;
    vector<ll> tree;

    ll merge(ll a, ll b) {
        return max(a , b); // Change operation here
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

    ll query(int node, int l, int r, int x, int wl) {
        if (r < wl) return -1;
        if (l == r){
          if (tree[node] >= x and l >= wl) return l;
          return -1;
        } 
        int mid = (l + r) / 2;
        if (tree[2 * node] >= x) {
          ll ch1 = query(2 * node, l, mid, x, wl);
          if (ch1 != -1) return ch1;
        }
        return query(2 * node + 1, mid + 1, r, x, wl);
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    void update(int idx, ll val) { update(1, 0, n - 1, idx, val); }
    ll query(int x,int wl) { return query(1, 0, n - 1, x, wl); }
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    SegTree st(a);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int idx; ll val;
            cin >> idx >> val;      // if 1-indexed input, use idx - 1
            st.update(idx, val);
        } else {
            int x,wl;
            cin >> x >> wl;          // if 1-indexed input, use l - 1, r - 1
            cout << st.query(x,wl) << '\n';
        }
    }
    return 0;
}