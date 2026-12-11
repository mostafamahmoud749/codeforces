#include <bits/stdc++.h>
#define ll long long
using namespace std;

struct SegTree {
    static constexpr array<ll, 41> NEUTRAL{};
    int n;
    vector<array<ll,41>> tree;

    array<ll,41> merge(array<ll, 41> a, array<ll, 41> b) {
        for (int i=0; i<41 ; i++) {
          a[i] |= b[i];
        }
        return a; // Change operation here
    }

    SegTree(int n) : n(n), tree(4 * n, NEUTRAL) {}

    SegTree(const vector<ll>& a) : n((int)a.size()), tree(4 * n, NEUTRAL) {
        if (n > 0) build(a, 1, 0, n - 1);
    }

    void build(const vector<ll>& a, int node, int l, int r) {
        if (l == r) {
            tree[node][a[l]] = 1;
            return;
        }
        int mid = (l + r) / 2;
        build(a, 2 * node, l, mid);
        build(a, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int node, int l, int r, int idx, ll val) {
        if (l == r) {
            tree[node] = NEUTRAL;
            tree[node][val] = 1;
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid)
            update(2 * node, l, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, r, idx, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    array<ll, 41> query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return NEUTRAL;       // Completely outside
        if (ql <= l && r <= qr) return tree[node];  // Completely inside
        int mid = (l + r) / 2;
        array<ll, 41> left_res = query(2 * node, l, mid, ql, qr);
        array<ll, 41> right_res = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left_res, right_res);
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    void update(int idx, ll val) { update(1, 0, n - 1, idx, val); }
    array<ll, 41> query(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }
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
        if (type == 2) {
            int idx; ll val;
            cin >> idx >> val;      
            st.update(idx - 1, val);
        } else {
            int l, r;
            cin >> l >> r; 
            int x = 0;         
            array<ll, 41> res = st.query(l - 1, r - 1);
            for (int i=0; i<41 ;i++) x+= res[i];
            cout<< x << '\n';
        }
    }
    return 0;
}