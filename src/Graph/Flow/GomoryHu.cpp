// Gomory-Hu Tree all-pairs min-cut (0-indexed, undirected DinicFlow with bi = true).
// Usage: DinicFlow f(n); f.addEdge(u,v,cap,true); auto d = gomoryHu(f); // d[u][v] = min u-v cut
vector<vector<long long>> gomoryHu(DinicFlow &network) {
    int n = network.n;
    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> d(n, vector<long long>(n, INF));
    vector<int> p(n, 0);
    for (int i = 1; i < n; ++i) {
        network.resetFlow();
        long long flow = network.maxFlow(i, p[i]);
        for (int j = i + 1; j < n; ++j)
            if (network.dist[j] >= 0 && p[j] == p[i]) p[j] = i;
        d[i][p[i]] = d[p[i]][i] = flow;
        for (int j = 0; j < i; ++j) d[i][j] = d[j][i] = min(flow, d[p[i]][j]);
    }
    return d;
}
