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
            tree[node] = 0;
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

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    vector<ll> a(n * 2);
    for (int i = 0; i < n*2; i++) cin >> a[i];

    vector<int> fir (n*2 , -1);
    vector<ll> res(n,0);

    SegTree st(a);

    for (int i=0 ; i < (2*n) ; i++) {

      if (fir[a[i]] == -1) {

        fir[a[i]] = i;
        st.update(fir[a[i]], 1);        

      }else {
        st.update(fir[a[i]], 0);
        res[a[i]-1] += st.query(fir[a[i]],i);
      }
    }

    fill(fir.begin(), fir.end(), -1);
    reverse(a.begin() , a.end());

    for (int i=0 ; i < (2*n) ; i++) {

      if (fir[a[i]] == -1) {

        fir[a[i]] = i;
        st.update(fir[a[i]], 1);
        
        

      }else {
        st.update(fir[a[i]], 0);
        res[a[i]-1] += st.query(fir[a[i]],i);
      }
    }

    for (int i=0; i<n ; i++) cout<< res[i] << " ";
    return 0;
}