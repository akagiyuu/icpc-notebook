// Find all triangles (3-cycles) in simple undirected graph: O(N + M*sqrt(M)), 0-indexed.
vector<tuple<int, int, int>> find_all_triangles(int n, vector<pair<int, int>> edges) {
    for (auto &[u, v] : edges) if (u > v) swap(u, v);
    sort(edges.begin(), edges.end());
    edges.erase(unique(edges.begin(), edges.end()), edges.end());
    vector<int> deg(n, 0);
    for (auto &[u, v] : edges) if (u != v) ++deg[u], ++deg[v];
    vector<vector<int>> adj(n);
    for (auto [u, v] : edges) {
        if (u == v) continue;
        if (deg[u] > deg[v] || (deg[u] == deg[v] && u > v)) swap(u, v);
        adj[u].push_back(v);
    }
    vector<tuple<int, int, int>> res;
    vector<char> good(n, 0);
    for (int i = 0; i < n; ++i) {
        for (int j : adj[i]) good[j] = 1;
        for (int j : adj[i])
            for (int k : adj[j]) if (good[k]) res.emplace_back(i, j, k);
        for (int j : adj[i]) good[j] = 0;
    }
    return res;
}
