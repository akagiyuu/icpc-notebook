// Mo's Algorithm on Trees (0-indexed): path queries u..v in O((N + Q) * sqrt(N)).
// Usage: MoOnTree mo(n); mo.addEdge(u,v); auto ans = mo.solve(qs, toggle, calc);
// toggle(u): if (vis[u]) del(a[u]); else add(a[u]); vis[u] ^= 1;
struct MoOnTree {
    int n, LOG, timer = 0;
    vector<vector<int>> g, up;
    vector<int> st, en, tour, dep;
    MoOnTree(int _n) : n(_n), LOG(32 - __builtin_clz(max(1, _n))),
        g(_n), up(_n, vector<int>(LOG)), st(_n), en(_n), tour(2 * _n), dep(_n) {}
    void addEdge(int u, int v) { g[u].push_back(v); g[v].push_back(u); }
    void dfs(int u, int p) {
        st[u] = timer; tour[timer++] = u;
        up[u][0] = p;
        for (int j = 1; j < LOG; ++j) up[u][j] = up[up[u][j - 1]][j - 1];
        for (int v : g[u]) if (v != p) { dep[v] = dep[u] + 1; dfs(v, u); }
        en[u] = timer; tour[timer++] = u;
    }
    int lca(int u, int v) const {
        if (dep[u] < dep[v]) swap(u, v);
        int d = dep[u] - dep[v];
        for (int j = 0; j < LOG; ++j) if ((d >> j) & 1) u = up[u][j];
        if (u == v) return u;
        for (int j = LOG - 1; j >= 0; --j)
            if (up[u][j] != up[v][j]) u = up[u][j], v = up[v][j];
        return up[u][0];
    }
    template <class Toggle, class Calc>
    vector<long long> solve(const vector<pair<int, int>> &raw, Toggle toggle, Calc calc, int root = 0) {
        timer = 0; dep[root] = 0; dfs(root, root);
        struct Q { int l, r, extra, id; };
        vector<Q> qs; qs.reserve(raw.size());
        for (int i = 0; i < (int)raw.size(); ++i) {
            auto [u, v] = raw[i];
            if (st[u] > st[v]) swap(u, v);
            int p = lca(u, v);
            if (p == u) qs.push_back({st[u], st[v], -1, i});
            else qs.push_back({en[u], st[v], p, i});
        }
        int B = max(1, (int)sqrt(2.0 * n));
        sort(qs.begin(), qs.end(), [&](const Q &a, const Q &b) {
            int ba = a.l / B, bb = b.l / B;
            if (ba != bb) return ba < bb;
            return (ba & 1) ? a.r > b.r : a.r < b.r;
        });
        vector<long long> ans(raw.size());
        int L = 0, R = -1;
        for (auto &q : qs) {
            while (L > q.l) toggle(tour[--L]);
            while (R < q.r) toggle(tour[++R]);
            while (L < q.l) toggle(tour[L++]);
            while (R > q.r) toggle(tour[R--]);
            if (q.extra != -1) toggle(q.extra);
            ans[q.id] = calc();
            if (q.extra != -1) toggle(q.extra);
        }
        return ans;
    }
};
