// Stoer-Wagner Global Min-Cut (undirected weighted, 0-indexed): O(V^3).
// Usage: w[u][v]=w[v][u]=cap (0 if none); auto [cut_w, side] = globalMinCut(w);
pair<long long, vector<int>> globalMinCut(vector<vector<long long>> weights) {
    int n = weights.size();
    vector<int> used(n);
    vector<vector<int>> co(n);
    for (int i = 0; i < n; ++i) co[i] = {i};
    long long best_w = LLONG_MAX;
    vector<int> best_cut;
    for (int ph = n - 1; ph >= 1; --ph) {
        vector<long long> w = weights[0];
        vector<int> added = used;
        int prev = 0, last = 0;
        for (int i = 0; i < ph; ++i) {
            prev = last;
            last = -1;
            for (int j = 1; j < n; ++j)
                if (!added[j] && (last == -1 || w[j] > w[last])) last = j;
            if (i == ph - 1) {
                if (w[last] < best_w) best_w = w[last], best_cut = co[last];
                for (int j = 0; j < n; ++j) weights[prev][j] += weights[last][j];
                for (int j = 0; j < n; ++j) weights[j][prev] = weights[prev][j];
                co[prev].insert(co[prev].end(), co[last].begin(), co[last].end());
                used[last] = 1;
            } else {
                for (int j = 0; j < n; ++j) w[j] += weights[last][j];
                added[last] = 1;
            }
        }
    }
    return {best_w, best_cut};
}
