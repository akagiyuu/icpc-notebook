// HLD (1-indexed [1..n]) with Lazy Sum SegTree: path/subtree update & query, LCA.
// Usage: HLD h(n); h.addEdge(u,v); h.build(1); h.path_add(u,v,val,isEdge); h.path_sum(u,v,isEdge);
struct HLD {
    int n, cur_pos = 1;
    vector<vector<int>> adj;
    vector<int> par, dep, heavy, head, pos, sub;
    vector<ll> st, lz;
    HLD(int _n = 0) { if (_n) init(_n); }
    void init(int _n) {
        n = _n; cur_pos = 1;
        adj.assign(n + 1, {}); par.assign(n + 1, 0); dep.assign(n + 1, 0);
        heavy.assign(n + 1, -1); head.assign(n + 1, 0); pos.assign(n + 1, 0); sub.assign(n + 1, 0);
        st.assign(4 * n + 5, 0); lz.assign(4 * n + 5, 0);
    }
    void addEdge(int u, int v) { adj[u].push_back(v); adj[v].push_back(u); }
    int dfs(int u, int p) {
        par[u] = p; sub[u] = 1; int mx = 0;
        for (int v : adj[u]) if (v != p) {
            dep[v] = dep[u] + 1;
            int s = dfs(v, u);
            if (s > mx) mx = s, heavy[u] = v;
            sub[u] += s;
        }
        return sub[u];
    }
    void decomp(int u, int h) {
        head[u] = h; pos[u] = cur_pos++;
        if (heavy[u] != -1) decomp(heavy[u], h);
        for (int v : adj[u]) if (v != par[u] && v != heavy[u]) decomp(v, v);
    }
    void build(int root = 1) { dep[root] = 0; dfs(root, 0); cur_pos = 1; decomp(root, root); }
    void apply(int p, int l, int r, ll v) { st[p] += v * (r - l + 1); lz[p] += v; }
    void push(int p, int l, int r) {
        if (lz[p] && l != r) {
            int m = (l + r) >> 1;
            apply(p << 1, l, m, lz[p]); apply(p << 1 | 1, m + 1, r, lz[p]); lz[p] = 0;
        }
    }
    void seg_add(int p, int l, int r, int ql, int qr, ll v) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { apply(p, l, r, v); return; }
        push(p, l, r); int m = (l + r) >> 1;
        seg_add(p << 1, l, m, ql, qr, v); seg_add(p << 1 | 1, m + 1, r, ql, qr, v);
        st[p] = st[p << 1] + st[p << 1 | 1];
    }
    ll seg_qry(int p, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return st[p];
        push(p, l, r); int m = (l + r) >> 1;
        return seg_qry(p << 1, l, m, ql, qr) + seg_qry(p << 1 | 1, m + 1, r, ql, qr);
    }
    int lca(int a, int b) const {
        while (head[a] != head[b]) {
            if (dep[head[a]] > dep[head[b]]) a = par[head[a]];
            else b = par[head[b]];
        }
        return dep[a] < dep[b] ? a : b;
    }
    void path_add(int u, int v, ll val, bool isEdge = false) {
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) swap(u, v);
            seg_add(1, 1, n, pos[head[u]], pos[u], val);
            u = par[head[u]];
        }
        if (dep[u] < dep[v]) swap(u, v);
        if (pos[v] + isEdge <= pos[u]) seg_add(1, 1, n, pos[v] + isEdge, pos[u], val);
    }
    ll path_sum(int u, int v, bool isEdge = false) {
        ll res = 0;
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) swap(u, v);
            res += seg_qry(1, 1, n, pos[head[u]], pos[u]);
            u = par[head[u]];
        }
        if (dep[u] < dep[v]) swap(u, v);
        if (pos[v] + isEdge <= pos[u]) res += seg_qry(1, 1, n, pos[v] + isEdge, pos[u]);
        return res;
    }
    void subtree_add(int u, ll val) { seg_add(1, 1, n, pos[u], pos[u] + sub[u] - 1, val); }
    ll subtree_sum(int u) { return seg_qry(1, 1, n, pos[u], pos[u] + sub[u] - 1); }
};
