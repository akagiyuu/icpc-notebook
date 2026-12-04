// Eulerian Path / Circuit (Hierholzer, 0-indexed): O(V + E), directed & undirected.
// Usage: Eulerian eu(n, isDirected); eu.addEdge(u,v); auto path = eu.run(opt_start); // len M+1 or {}
struct Eulerian {
    int n, m = 0;
    bool directed;
    vector<vector<pair<int, int>>> g;
    vector<int> indeg, outdeg;
    Eulerian(int _n, bool _dir) : n(_n), directed(_dir), g(_n), indeg(_n), outdeg(_n) {}
    void addEdge(int u, int v) {
        g[u].push_back({v, m});
        if (directed) ++outdeg[u], ++indeg[v];
        else g[v].push_back({u, m}), ++outdeg[u], ++outdeg[v];
        ++m;
    }
    vector<int> run(int start = -1) {
        if (n == 0) return {};
        int odd = 0, st = -1, en = -1;
        for (int i = 0; i < n; ++i) {
            if (directed) {
                int d = outdeg[i] - indeg[i];
                if (d == 1) { if (st != -1) return {}; st = i; }
                else if (d == -1) { if (en != -1) return {}; en = i; }
                else if (d != 0) return {};
            } else if (outdeg[i] & 1) { ++odd; if (st == -1) st = i; }
        }
        if (!directed && odd != 0 && odd != 2) return {};
        if (directed && (st == -1) != (en == -1)) return {};
        if (start != -1) {
            if (st != -1 && ((directed && start != st) || (!directed && !(outdeg[start] & 1)))) return {};
            st = start;
        }
        if (st == -1) for (int i = 0; i < n; ++i) if (outdeg[i]) { st = i; break; }
        if (st == -1) return {0};
        vector<int> ptr(n, 0), path, stk = {st};
        vector<char> used(m, 0);
        while (!stk.empty()) {
            int u = stk.back();
            while (ptr[u] < (int)g[u].size() && used[g[u][ptr[u]].second]) ++ptr[u];
            if (ptr[u] == (int)g[u].size()) { path.push_back(u); stk.pop_back(); }
            else { auto [v, id] = g[u][ptr[u]++]; used[id] = 1; stk.push_back(v); }
        }
        if ((int)path.size() != m + 1) return {};
        reverse(path.begin(), path.end());
        return path;
    }
};
