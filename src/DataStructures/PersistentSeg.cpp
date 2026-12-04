// Persistent Segment Tree (1-indexed [1..n]): point add, range sum, 1-root & 2-root kth.
// Usage: PersistentSeg st(V); rt[0]=0; rt[i]=st.update_add(rt[i-1], a[i], 1);
// Range k-th on [l,r]: st.kth(rt[l-1], rt[r], k); sum on version v: st.query(rt[v], l, r);
struct PersistentSeg {
    struct Node { ll sum = 0; int l = 0, r = 0; };
    vector<Node> seg;
    int n = 0;
    PersistentSeg(int _n = 0) { init(_n); }
    void init(int _n, int cap = 1 << 20) {
        n = _n; seg.clear(); seg.reserve(cap);
        seg.emplace_back(); // 0 = null node
    }
    int newNode() { seg.emplace_back(); return (int)seg.size() - 1; }
    int newNode(const Node &v) { seg.push_back(v); return (int)seg.size() - 1; }
    int build(const vector<ll> &a, int l, int r) {
        int id = newNode();
        if (l == r) { seg[id].sum = a[l]; return id; }
        int m = (l + r) >> 1;
        int lc = build(a, l, m), rc = build(a, m + 1, r);
        seg[id].l = lc; seg[id].r = rc;
        seg[id].sum = seg[lc].sum + seg[rc].sum;
        return id;
    }
    int build(const vector<ll> &a) { return n > 0 ? build(a, 1, n) : 0; }
    int upd(int prev, int l, int r, int pos, ll delta) {
        int id = newNode(seg[prev]);
        if (l == r) { seg[id].sum += delta; return id; }
        int m = (l + r) >> 1;
        if (pos <= m) { int ch = upd(seg[prev].l, l, m, pos, delta); seg[id].l = ch; }
        else { int ch = upd(seg[prev].r, m + 1, r, pos, delta); seg[id].r = ch; }
        seg[id].sum = seg[seg[id].l].sum + seg[seg[id].r].sum;
        return id;
    }
    int update_add(int root, int pos, ll delta) { return upd(root, 1, n, pos, delta); }
    ll qry(int id, int l, int r, int ql, int qr) const {
        if (!id || ql > r || qr < l) return 0;
        if (ql <= l && r <= qr) return seg[id].sum;
        int m = (l + r) >> 1;
        return qry(seg[id].l, l, m, ql, qr) + qry(seg[id].r, m + 1, r, ql, qr);
    }
    ll query(int root, int ql, int qr) const { return qry(root, 1, n, ql, qr); }
    // k-th smallest in version diff (rootR - rootL), pass rootL = 0 for single version (1-indexed k)
    int kth(int rootL, int rootR, ll k) const {
        if (seg[rootR].sum - seg[rootL].sum < k) return -1;
        int l = 1, r = n;
        while (l < r) {
            int m = (l + r) >> 1;
            ll leftCnt = seg[seg[rootR].l].sum - seg[seg[rootL].l].sum;
            if (k <= leftCnt) { rootL = seg[rootL].l; rootR = seg[rootR].l; r = m; }
            else { k -= leftCnt; rootL = seg[rootL].r; rootR = seg[rootR].r; l = m + 1; }
        }
        return l;
    }
};
