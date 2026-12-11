#include <bits/stdc++.h>
#define ll long long
using namespace std;

struct SegTree {
    static constexpr ll NEUTRAL = 1e18; // 0 for sum, LLONG_MAX for min, LLONG_MIN for max
    int n;
    vector<ll> tree;

    ll merge(ll a, ll b) {
        return min(a , b); // Change operation here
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

    ll query(int node, int l, int r, int ql, int qr, int p) {
        if (qr < l || r < ql || tree[node] > p) return 0;
        if (l == r) {
          tree[node] = NEUTRAL;
          return 1;
        }
        int mid = (l + r) / 2;
        ll left_res = query(2 * node, l, mid, ql, qr, p);
        ll right_res = query(2 * node + 1, mid + 1, r, ql, qr, p);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
        return left_res + right_res;
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    void update(int idx, ll val) { update(1, 0, n - 1, idx, val); }
    ll query(int ql, int qr, int p) { return query(1, 0, n - 1, ql, qr, p); }
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;


    SegTree st(n);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int idx; ll val;
            cin >> idx >> val;      // if 1-indexed input, use idx - 1
            st.update(idx, val);
        } else {
            int l, r, p;
            cin >> l >> r >> p;          // if 1-indexed input, use l - 1, r - 1
            cout << st.query(l, r - 1, p) << '\n';
        }
    }
    return 0;
}