// Bridges, Articulation Points, Bridge Tree (EBCC) & Block-Cut Tree (BCC), 0-indexed (multi-edges ok).
// Usage: Biconnected bc(n); bc.addEdge(u,v); bc.run(); // bridges, isAP[u], bridgeTree(), blockCutTree()
struct Biconnected {
    int n, m = 0, timer = 0, ebccCnt = 0;
    vector<vector<pair<int, int>>> g;
    vector<int> tin, low, stkE, stkV, ebcc;
    vector<char> isAP;
    vector<vector<int>> bcc; // vertex biconnected components (blocks)
    vector<pair<int, int>> bridges;
    Biconnected(int _n = 0) : n(_n), g(_n), tin(_n, 0), low(_n, 0), ebcc(_n, -1), isAP(_n, 0) {}
    void addEdge(int u, int v) {
        if (u == v) return;
        g[u].push_back({v, m}); g[v].push_back({u, m}); ++m;
    }
    void dfs(int u, int pe) {
        tin[u] = low[u] = ++timer;
        stkE.push_back(u); stkV.push_back(u);
        int ch = 0;
        for (auto [v, id] : g[u]) if (id != pe) {
            if (tin[v]) low[u] = min(low[u], tin[v]);
            else {
                ++ch; dfs(v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) bridges.push_back({u, v});
                if (low[v] >= tin[u]) {
                    if (pe != -1) isAP[u] = 1;
                    bcc.push_back({u});
                    while (true) {
                        int x = stkV.back(); stkV.pop_back();
                        bcc.back().push_back(x);
                        if (x == v) break;
                    }
                }
            }
        }
        if (pe == -1 && ch > 1) isAP[u] = 1;
        if (pe == -1 && ch == 0) bcc.push_back({u});
        if (low[u] == tin[u]) {
            while (true) {
                int x = stkE.back(); stkE.pop_back();
                ebcc[x] = ebccCnt;
                if (x == u) break;
            }
            ++ebccCnt;
        }
    }
    void run() { for (int i = 0; i < n; ++i) if (!tin[i]) { stkV.clear(); dfs(i, -1); } }
    // Bridge tree on [0..ebccCnt-1]
    vector<vector<int>> bridgeTree() const {
        vector<vector<int>> t(ebccCnt);
        for (auto [u, v] : bridges) t[ebcc[u]].push_back(ebcc[v]), t[ebcc[v]].push_back(ebcc[u]);
        return t;
    }
    // Block-Cut Tree: nodes [0..n-1] are original vertices, [n..n+bcc.size()-1] are blocks
    vector<vector<int>> blockCutTree() const {
        vector<vector<int>> t(n + bcc.size());
        for (int i = 0; i < (int)bcc.size(); ++i)
            for (int u : bcc[i]) t[u].push_back(n + i), t[n + i].push_back(u);
        return t;
    }
};
