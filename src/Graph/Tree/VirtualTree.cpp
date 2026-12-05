// Virtual Tree (Auxiliary Tree) + Binary Lifting LCA (0-indexed).
// Usage: VirtualTree t(n); t.addEdge(u,v); t.init(0); auto vs = t.build(S); // root=vs[0], kids=t.vt[u]
struct VirtualTree {
    int n, LOG, timer;
    vector<vector<int>> g, up, vt;
    vector<int> tin, tout, dep;
    VirtualTree(int _n) : n(_n), LOG(32 - __builtin_clz(max(1, _n))), timer(0),
        g(_n), up(_n, vector<int>(LOG)), vt(_n), tin(_n), tout(_n), dep(_n) {}
    void addEdge(int u, int v) { g[u].push_back(v); g[v].push_back(u); }
    void dfs(int u, int p) {
        tin[u] = ++timer;
        up[u][0] = p;
        for (int j = 1; j < LOG; ++j) up[u][j] = up[up[u][j - 1]][j - 1];
        for (int v : g[u]) if (v != p) {
            dep[v] = dep[u] + 1;
            dfs(v, u);
        }
        tout[u] = timer;
    }
    void init(int root = 0) { dfs(root, root); }
    bool isAnc(int u, int v) const { return tin[u] <= tin[v] && tout[v] <= tout[u]; }
    int lca(int u, int v) const {
        if (isAnc(u, v)) return u;
        if (isAnc(v, u)) return v;
        for (int j = LOG - 1; j >= 0; --j)
            if (!isAnc(up[u][j], v)) u = up[u][j];
        return up[u][0];
    }
    // Returns sorted list of virtual tree nodes; nodes[0] is the root, vt[u] stores directed children
    vector<int> build(vector<int> nodes) {
        auto cmp = [&](int u, int v) { return tin[u] < tin[v]; };
        sort(nodes.begin(), nodes.end(), cmp);
        nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());
        int m = nodes.size();
        for (int i = 0; i + 1 < m; ++i) nodes.push_back(lca(nodes[i], nodes[i + 1]));
        sort(nodes.begin(), nodes.end(), cmp);
        nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());
        for (int u : nodes) vt[u].clear();
        for (int i = 1; i < (int)nodes.size(); ++i)
            vt[lca(nodes[i - 1], nodes[i])].push_back(nodes[i]);
        return nodes;
    }
};
