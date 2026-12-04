// Knuth Optimization: dp[i][j] = min_{i<=k<j}(dp[i][k] + dp[k+1][j]) + C(i, j) in O(N^2).
// Req (a<=b<=c<=d): C(b,c) <= C(a,d) & C(a,c)+C(b,d) <= C(a,d)+C(b,c).
// Usage: ll ans = knuth_dp(n, base, [&](int l, int r){ return pref[r+1] - pref[l]; });
template <class Cost>
long long knuth_dp(int n, const vector<long long> &base, Cost C) {
    const long long INF = 4e18;
    vector<vector<long long>> dp(n, vector<long long>(n, INF));
    vector<vector<int>> opt(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) dp[i][i] = base[i], opt[i][i] = i;
    for (int i = n - 2; i >= 0; --i) {
        for (int j = i + 1; j < n; ++j) {
            long long best = INF, cost = C(i, j);
            int l = opt[i][j - 1], r = min(j - 1, opt[i + 1][j]);
            for (int k = l; k <= r; ++k) {
                if (dp[i][k] >= INF / 2 || dp[k + 1][j] >= INF / 2) continue;
                long long val = dp[i][k] + dp[k + 1][j] + cost;
                if (val <= best) best = val, opt[i][j] = k;
            }
            dp[i][j] = best;
        }
    }
    return n ? dp[0][n - 1] : 0;
}
