// Offline Dynamic Connectivity (SegTree over time [0..T-1] + RollbackUF): O((Q+T) log T log N).
// Usage: DynamicConn dc(n, T); dc.addEdge(u, v, l, r) for each edge's live interval; auto comps = dc.solve();
struct DynamicConn {
    int T, comps;
    vector<vector<pair<int, int>>> tree;
    RollbackUF uf;
    DynamicConn(int n, int _T) : T(_T), comps(n), tree(4 * max(1, _T) + 4), uf(n) {}
    void addEdge(int id, int l, int r, int ql, int qr, pair<int, int> e) {
        if (qr < l || r < ql || ql > qr) return;
        if (ql <= l && r <= qr) { tree[id].push_back(e); return; }
        int m = (l + r) >> 1;
        addEdge(id << 1, l, m, ql, qr, e);
        addEdge(id << 1 | 1, m + 1, r, ql, qr, e);
    }
    void addEdge(int u, int v, int l, int r) { addEdge(1, 0, T - 1, l, r, {u, v}); }
    void dfs(int id, int l, int r, vector<int> &ans) {
        int snap = uf.time(), prev_c = comps;
        for (auto &[u, v] : tree[id]) if (uf.join(u, v)) --comps;
        if (l == r) ans[l] = comps;
        else {
            int m = (l + r) >> 1;
            dfs(id << 1, l, m, ans);
            dfs(id << 1 | 1, m + 1, r, ans);
        }
        uf.rollback(snap);
        comps = prev_c;
    }
    vector<int> solve() {
        vector<int> ans(T);
        if (T > 0) dfs(1, 0, T - 1, ans);
        return ans;
    }
};
