// Centroid Decomposition (0-indexed): O(N log N).
// Usage: CentroidDecomp cd(n); cd.addEdge(u,v); cd.decompose(0, -1, [&](int c){ /* paths thru c */ });
struct CentroidDecomp {
    int n;
    vector<vector<int>> adj;
    vector<int> sub, par;
    vector<char> vis;
    CentroidDecomp(int _n = 0) : n(_n), adj(_n), sub(_n), par(_n, -1), vis(_n, 0) {}
    void addEdge(int u, int v) { adj[u].push_back(v); adj[v].push_back(u); }
    int dfs_sz(int u, int p) {
        sub[u] = 1;
        for (int v : adj[u]) if (v != p && !vis[v]) sub[u] += dfs_sz(v, u);
        return sub[u];
    }
    int find_c(int u, int p, int tot) {
        for (int v : adj[u]) if (v != p && !vis[v] && sub[v] * 2 > tot) return find_c(v, u, tot);
        return u;
    }
    template <class F>
    void decompose(int u, int p, F process) {
        int c = find_c(u, -1, dfs_sz(u, -1));
        vis[c] = 1; par[c] = p;
        process(c);
        for (int v : adj[c]) if (!vis[v]) decompose(v, c, process);
    }
};
