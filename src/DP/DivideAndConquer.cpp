// Divide & Conquer DP: dp_cur[i] = min_{optl<=k<=min(i-1,optr)} (dp_prev[k] + C(k+1, i))
// Req: opt[i]<=opt[i+1] (QI: C(a,c)+C(b,d) <= C(a,d)+C(b,c)).
// Usage: dp_prev={0, INF..}; for (j=1..K) { dp_cur.assign(n+1, INF); compute(1, n, 0, n-1); swap(dp_prev, dp_cur); }
vector<long long> dp_prev, dp_cur;
long long C(int l, int r); // define problem cost on [l, r]
void compute(int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) >> 1;
    pair<long long, int> best = {LLONG_MAX, -1};
    for (int k = optl; k <= min(mid - 1, optr); ++k) {
        if (dp_prev[k] >= LLONG_MAX / 2) continue;
        best = min(best, {dp_prev[k] + C(k + 1, mid), k});
    }
    dp_cur[mid] = best.first;
    int opt = (best.second == -1 ? optl : best.second);
    compute(l, mid - 1, optl, opt);
    compute(mid + 1, r, opt, optr);
}
