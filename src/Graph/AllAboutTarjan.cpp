// Tarjan SCC (0-indexed): comp[] in REVERSE topo order (u->v => comp[u] >= comp[v]).
// Usage: TarjanSCC scc(n); scc.addEdge(u,v); scc.run(); auto dag = scc.buildCondensation();
// Note: for Bridges & Articulation Points, see Biconnected.cpp.
struct TarjanSCC {
    int n, timer = 0, sccCnt = 0;
    vector<vector<int>> g;
    vector<int> disc, low, comp, st;
    vector<char> inSt;
    TarjanSCC(int _n = 0) { init(_n); }
    void init(int _n) {
        n = _n; timer = sccCnt = 0; st.clear();
        g.assign(n, {}); disc.assign(n, 0); low.assign(n, 0); comp.assign(n, -1); inSt.assign(n, 0);
    }
    void addEdge(int u, int v) { g[u].push_back(v); }
    void dfs(int u) {
        disc[u] = low[u] = ++timer;
        st.push_back(u); inSt[u] = 1;
        for (int v : g[u]) {
            if (!disc[v]) dfs(v), low[u] = min(low[u], low[v]);
            else if (inSt[v]) low[u] = min(low[u], disc[v]);
        }
        if (low[u] == disc[u]) {
            while (true) {
                int v = st.back(); st.pop_back(); inSt[v] = 0;
                comp[v] = sccCnt;
                if (v == u) break;
            }
            ++sccCnt;
        }
    }
    void run() { for (int i = 0; i < n; ++i) if (!disc[i]) dfs(i); }
    vector<vector<int>> buildCondensation() const {
        vector<vector<int>> cg(sccCnt);
        for (int u = 0; u < n; ++u)
            for (int v : g[u]) if (comp[u] != comp[v]) cg[comp[u]].push_back(comp[v]);
        for (auto &a : cg) sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end());
        return cg;
    }
};
