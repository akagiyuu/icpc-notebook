// Lazy Segment Tree + Walk on SegTree (1-indexed [1, n]):
// find_first(l, r, x): smallest i in [l, r] with a[i] >= x in O(log N) (-1 if none).
struct LazySegWalk {
    static constexpr long long INF = 4e18;
    int n;
    vector<long long> mx, lz;
    LazySegWalk(int _n = 0) { if (_n) init(_n); }
    void init(int _n) { n = _n; mx.assign(4 * n + 5, 0); lz.assign(4 * n + 5, 0); }
    void build(const vector<long long> &a, int p, int l, int r) { // a is 1-indexed
        if (l == r) { mx[p] = a[l]; return; }
        int m = (l + r) >> 1;
        build(a, p << 1, l, m); build(a, p << 1 | 1, m + 1, r);
        mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
    }
    void build(const vector<long long> &a) { init((int)a.size() - 1); build(a, 1, 1, n); }
    void apply(int p, long long v) { mx[p] += v; lz[p] += v; }
    void push(int p) {
        if (lz[p]) { apply(p << 1, lz[p]); apply(p << 1 | 1, lz[p]); lz[p] = 0; }
    }
    void add(int p, int l, int r, int ql, int qr, long long v) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { apply(p, v); return; }
        push(p); int m = (l + r) >> 1;
        add(p << 1, l, m, ql, qr, v); add(p << 1 | 1, m + 1, r, ql, qr, v);
        mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
    }
    long long qmax(int p, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return -INF;
        if (ql <= l && r <= qr) return mx[p];
        push(p); int m = (l + r) >> 1;
        return max(qmax(p << 1, l, m, ql, qr), qmax(p << 1 | 1, m + 1, r, ql, qr));
    }
    int find_first(int p, int l, int r, int ql, int qr, long long x) {
        if (qr < l || r < ql || mx[p] < x) return -1;
        if (l == r) return l;
        push(p); int m = (l + r) >> 1;
        int res = find_first(p << 1, l, m, ql, qr, x);
        return res != -1 ? res : find_first(p << 1 | 1, m + 1, r, ql, qr, x);
    }
    void add(int l, int r, long long v) { add(1, 1, n, l, r, v); }
    long long qmax(int l, int r) { return qmax(1, 1, n, l, r); }
    int find_first(int l, int r, long long x) { return find_first(1, 1, n, l, r, x); }
};
