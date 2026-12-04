// Min-cost bipartite matching (0-indexed, requires N <= M): O(N^2 * M).
// Usage: auto [cost, match] = hungarian(a); // row i -> col match[i]; MAX cost: negate a & result.
pair<long long, vector<int>> hungarian(const vector<vector<long long>> &a) {
    int n = a.size(), m = n ? a[0].size() : 0;
    const long long INF = 4e18;
    vector<long long> u(n + 1), v(m + 1);
    vector<int> p(m + 1), way(m + 1);
    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        vector<long long> minv(m + 1, INF);
        vector<char> used(m + 1, false);
        do {
            used[j0] = true;
            int i0 = p[j0], j1 = 0;
            long long delta = INF;
            for (int j = 1; j <= m; ++j) if (!used[j]) {
                long long cur = a[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < minv[j]) minv[j] = cur, way[j] = j0;
                if (minv[j] < delta) delta = minv[j], j1 = j;
            }
            for (int j = 0; j <= m; ++j) {
                if (used[j]) u[p[j]] += delta, v[j] -= delta;
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    vector<int> match(n, -1);
    for (int j = 1; j <= m; ++j) if (p[j]) match[p[j] - 1] = j - 1;
    return {-v[0], match};
}
