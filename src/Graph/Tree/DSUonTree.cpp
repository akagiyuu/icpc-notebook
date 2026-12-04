// DSU on Tree / Sack (0-indexed): O(N log N) subtree queries (NEVER call unordered_map::clear!).
// Usage: pass add(u), del(u), answer(u); use compressed array cnt[] for O(1) add/del.
struct DSUOnTree {
    int n, timer = 0;
    vector<vector<int>> g;
    vector<int> sub, heavy, tin, tout, ver;
    DSUOnTree(int _n) : n(_n), g(_n), sub(_n), heavy(_n, -1), tin(_n), tout(_n), ver(_n) {}
    void addEdge(int u, int v) { g[u].push_back(v); g[v].push_back(u); }
    void dfs_sz(int u, int p) {
        sub[u] = 1; tin[u] = timer; ver[timer++] = u;
        for (int v : g[u]) if (v != p) {
            dfs_sz(v, u); sub[u] += sub[v];
            if (heavy[u] == -1 || sub[v] > sub[heavy[u]]) heavy[u] = v;
        }
        tout[u] = timer - 1;
    }
    template <class Add, class Del, class Ans>
    void dfs(int u, int p, bool keep, Add add, Del del, Ans ans) {
        for (int v : g[u]) if (v != p && v != heavy[u]) dfs(v, u, false, add, del, ans);
        if (heavy[u] != -1) dfs(heavy[u], u, true, add, del, ans);
        for (int v : g[u]) if (v != p && v != heavy[u])
            for (int i = tin[v]; i <= tout[v]; ++i) add(ver[i]);
        add(u);
        ans(u);
        if (!keep) for (int i = tin[u]; i <= tout[u]; ++i) del(ver[i]);
    }
    template <class Add, class Del, class Ans>
    void run(int root, Add add, Del del, Ans ans) {
        timer = 0; dfs_sz(root, -1); dfs(root, -1, true, add, del, ans);
    }
};
