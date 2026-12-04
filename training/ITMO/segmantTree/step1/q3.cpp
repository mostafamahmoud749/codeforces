#include <bits/stdc++.h>
#define ll long long
using namespace std;

struct SegTree {
    static constexpr int NEUTRAL = 1e9; // 0 for sum, LLONG_MAX for min, LLONG_MIN for max
    int n;
    vector<pair<int,int>> tree;

    pair<int,int> merge(pair<int,int> a, pair<int,int> b) {
      if (a.first<b.first) return a;
      if (b.first<a.first) return b;
      return {a.first,a.second+b.second}; // Change operation here
    }

    SegTree(int n) : n(n), tree(4 * n, {NEUTRAL,1}) {}

    SegTree(const vector<ll>& a) : n((int)a.size()), tree(4 * n, {NEUTRAL,1}) {
        if (n > 0) build(a, 1, 0, n - 1);
    }

    void build(const vector<ll>& a, int node, int l, int r) {
        if (l == r) {
            tree[node] = {a[l],1};
            return;
        }
        int mid = (l + r) / 2;
        build(a, 2 * node, l, mid);
        build(a, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int node, int l, int r, int idx, ll val) {
        if (l == r) {
            tree[node] = {val,1};
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid)
            update(2 * node, l, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, r, idx, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    pair<int,int> query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return {NEUTRAL,0};       // Completely outside
        if (ql <= l && r <= qr) return tree[node];  // Completely inside
        int mid = (l + r) / 2;
        pair<int,int> left_res = query(2 * node, l, mid, ql, qr);
        pair<int,int> right_res = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left_res, right_res);
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    void update(int idx, ll val) { update(1, 0, n - 1, idx, val); }
    pair<int,int> query(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n,m;
    cin>>n>>m;

    vector<ll> a(n);
    for (int i=0;i<n;i++) cin>>a[i];

    SegTree st(a);

    while (m--) {
        int t;
        cin>>t;
        if (t==1) {
          int i,v;
          cin>>i>>v;

          st.update(i,v);
        }else {
          int l,r;
          cin>>l>>r;

          pair<int,int> res = st.query(l,r-1);

          cout<<res.first<<' '<<res.second<<"\n";
        }
    }
    return 0;
}