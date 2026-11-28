// Segment Tree Beats (Ji Driver, 1-indexed [1, n]):
// Ops: chmin(l,r,x), chmax(l,r,x), add(l,r,x), qsum(l,r), qmin(l,r), qmax(l,r).
// Time: O((N+Q)log N) without add; O((N+Q)log^2 N) with add.
struct SegTreeBeats {
    static constexpr long long INF = 4e18;
    int n;
    vector<long long> mx, smx, mn, smn, sum, lz;
    vector<int> cmx, cmn;
    SegTreeBeats(int _n = 0) { if (_n) init(_n); }
    void init(int _n) {
        n = _n;
        mx.assign(4 * n + 5, -INF); smx.assign(4 * n + 5, -INF);
        mn.assign(4 * n + 5, INF);  smn.assign(4 * n + 5, INF);
        sum.assign(4 * n + 5, 0);   lz.assign(4 * n + 5, 0);
        cmx.assign(4 * n + 5, 0);   cmn.assign(4 * n + 5, 0);
    }
    void pull(int p) {
        int l = p << 1, r = p << 1 | 1;
        sum[p] = sum[l] + sum[r];
        if (mx[l] == mx[r]) { mx[p] = mx[l]; cmx[p] = cmx[l] + cmx[r]; smx[p] = max(smx[l], smx[r]); }
        else if (mx[l] > mx[r]) { mx[p] = mx[l]; cmx[p] = cmx[l]; smx[p] = max(smx[l], mx[r]); }
        else { mx[p] = mx[r]; cmx[p] = cmx[r]; smx[p] = max(mx[l], smx[r]); }
        if (mn[l] == mn[r]) { mn[p] = mn[l]; cmn[p] = cmn[l] + cmn[r]; smn[p] = min(smn[l], smn[r]); }
        else if (mn[l] < mn[r]) { mn[p] = mn[l]; cmn[p] = cmn[l]; smn[p] = min(smn[l], mn[r]); }
        else { mn[p] = mn[r]; cmn[p] = cmn[r]; smn[p] = min(mn[l], smn[r]); }
    }
    void build(const vector<long long> &a, int p, int l, int r) { // a is 1-indexed
        if (l == r) {
            sum[p] = mx[p] = mn[p] = a[l];
            cmx[p] = cmn[p] = 1; smx[p] = -INF; smn[p] = INF;
            return;
        }
        int m = (l + r) >> 1;
        build(a, p << 1, l, m); build(a, p << 1 | 1, m + 1, r);
        pull(p);
    }
    void build(const vector<long long> &a) { init((int)a.size() - 1); build(a, 1, 1, n); }
    void apply_add(int p, int l, int r, long long v) {
        sum[p] += v * (r - l + 1); mx[p] += v; mn[p] += v; lz[p] += v;
        if (smx[p] != -INF) smx[p] += v;
        if (smn[p] != INF) smn[p] += v;
    }
    void apply_min(int p, long long v) {
        if (v >= mx[p]) return;
        sum[p] -= (mx[p] - v) * cmx[p];
        if (mn[p] == mx[p]) mn[p] = v;
        else if (smn[p] == mx[p]) smn[p] = v;
        mx[p] = v;
    }
    void apply_max(int p, long long v) {
        if (v <= mn[p]) return;
        sum[p] += (v - mn[p]) * cmn[p];
        if (mx[p] == mn[p]) mx[p] = v;
        else if (smx[p] == mn[p]) smx[p] = v;
        mn[p] = v;
    }
    void push(int p, int l, int r) {
        if (l == r) return;
        int m = (l + r) >> 1;
        if (lz[p]) { apply_add(p << 1, l, m, lz[p]); apply_add(p << 1 | 1, m + 1, r, lz[p]); lz[p] = 0; }
        apply_min(p << 1, mx[p]); apply_min(p << 1 | 1, mx[p]);
        apply_max(p << 1, mn[p]); apply_max(p << 1 | 1, mn[p]);
    }
    void chmin(int p, int l, int r, int ql, int qr, long long v) {
        if (qr < l || r < ql || mx[p] <= v) return;
        if (ql <= l && r <= qr && smx[p] < v) { apply_min(p, v); return; }
        push(p, l, r); int m = (l + r) >> 1;
        chmin(p << 1, l, m, ql, qr, v); chmin(p << 1 | 1, m + 1, r, ql, qr, v);
        pull(p);
    }
    void chmax(int p, int l, int r, int ql, int qr, long long v) {
        if (qr < l || r < ql || mn[p] >= v) return;
        if (ql <= l && r <= qr && smn[p] > v) { apply_max(p, v); return; }
        push(p, l, r); int m = (l + r) >> 1;
        chmax(p << 1, l, m, ql, qr, v); chmax(p << 1 | 1, m + 1, r, ql, qr, v);
        pull(p);
    }
    void add(int p, int l, int r, int ql, int qr, long long v) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { apply_add(p, l, r, v); return; }
        push(p, l, r); int m = (l + r) >> 1;
        add(p << 1, l, m, ql, qr, v); add(p << 1 | 1, m + 1, r, ql, qr, v);
        pull(p);
    }
    long long qsum(int p, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return sum[p];
        push(p, l, r); int m = (l + r) >> 1;
        return qsum(p << 1, l, m, ql, qr) + qsum(p << 1 | 1, m + 1, r, ql, qr);
    }
    long long qmin(int p, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return INF;
        if (ql <= l && r <= qr) return mn[p];
        push(p, l, r); int m = (l + r) >> 1;
        return min(qmin(p << 1, l, m, ql, qr), qmin(p << 1 | 1, m + 1, r, ql, qr));
    }
    long long qmax(int p, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return -INF;
        if (ql <= l && r <= qr) return mx[p];
        push(p, l, r); int m = (l + r) >> 1;
        return max(qmax(p << 1, l, m, ql, qr), qmax(p << 1 | 1, m + 1, r, ql, qr));
    }
    void chmin(int l, int r, long long v) { chmin(1, 1, n, l, r, v); }
    void chmax(int l, int r, long long v) { chmax(1, 1, n, l, r, v); }
    void add(int l, int r, long long v) { add(1, 1, n, l, r, v); }
    long long qsum(int l, int r) { return qsum(1, 1, n, l, r); }
    long long qmin(int l, int r) { return qmin(1, 1, n, l, r); }
    long long qmax(int l, int r) { return qmax(1, 1, n, l, r); }
};
