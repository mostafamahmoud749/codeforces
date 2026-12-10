#include <bits/stdc++.h>
#define ll long long
using namespace std;

struct SegTree {
    //                         seg,pref,suf,sum
    static constexpr array<ll,4> NEUTRAL = {0,0,0,0}; // 0 for sum, LLONG_MAX for min, LLONG_MIN for max
    int n;
    vector<array<ll,4>> tree;

    array<ll,4> merge(array<ll,4> a, array<ll,4> b) {
        return {
          max({a[0],b[0],a[2]+b[1]}),
          max({a[1],a[3]+b[1]}),
          max({b[2],b[3]+a[2]}),
          a[3]+b[3]
        };
    }

    SegTree(int n) : n(n), tree(4 * n, NEUTRAL) {}

    SegTree(const vector<ll>& a) : n((int)a.size()), tree(4 * n, NEUTRAL) {
        if (n > 0) build(a, 1, 0, n - 1);
    }

    void build(const vector<ll>& a, int node, int l, int r) {
        if (l == r) {
            tree[node] = {max(a[l],(ll)0),max(a[l],(ll)0),max(a[l],(ll)0),a[l]};
            return;
        }
        int mid = (l + r) / 2;
        build(a, 2 * node, l, mid);
        build(a, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int node, int l, int r, int idx, ll val) {
        if (l == r) {
            tree[node] = {max(val,(ll)0),max(val,(ll)0),max(val,(ll)0),val};
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid)
            update(2 * node, l, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, r, idx, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    array<ll,4> query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return NEUTRAL;       // Completely outside
        if (ql <= l && r <= qr) return tree[node];  // Completely inside
        int mid = (l + r) / 2;
        array<ll,4> left_res = query(2 * node, l, mid, ql, qr);
        array<ll,4> right_res = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left_res, right_res);
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    void update(int idx, ll val) { update(1, 0, n - 1, idx, val); }
    array<ll,4> query(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    SegTree st(a);

    cout << st.query(0,n-1)[0] << '\n';
    while (q--) {
        int idx; ll val;
        cin >> idx >> val;      
        st.update(idx, val);
        
        cout << st.query(0, n-1)[0] << '\n';
    }
    return 0;
}