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

    void update(int node, int l, int r, int idx) {
        if (l == r) {
            tree[node] = 1 - tree[node];
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid)
            update(2 * node, l, mid, idx);
        else
            update(2 * node + 1, mid + 1, r, idx);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    ll query(int node,int k, int l, int r) {
        if (l == r) return l;
        int mid = (l + r) / 2;
        if (tree[2 * node] <= k) {
            return query(2 * node + 1, k - tree[2 * node], mid + 1, r);
        } else {
            return query(2 * node, k , l, mid);
        }
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    void update(int idx) { update(1, 0, n - 1, idx); }
    ll query(int k) { return query(1, k ,0, n - 1); }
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
            int idx;
            cin >> idx;      // if 1-indexed input, use idx - 1
            st.update(idx);
        } else {
            int k;
            cin >> k;          // if 1-indexed input, use l - 1, r - 1
            cout << st.query(k) << '\n';
        }
    }
    return 0;
}