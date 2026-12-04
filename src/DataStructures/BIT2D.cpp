// Offline 2D Fenwick (1-indexed [1..n], prefix max; change max to += for sum).
// 1) Call fakeupdate(x, y) for every update; 2) init(); 3) update(x, y, val) / get(x, y).
struct Fenwick2D {
    int n;
    vector<vector<int>> ys;
    vector<vector<long long>> f;
    Fenwick2D(int _n = 0) : n(_n), ys(_n + 1), f(_n + 1) {}
    void fakeupdate(int x, int y) {
        for (int i = x; i <= n; i += i & -i) ys[i].push_back(y);
    }
    void init(long long def_val = 0) { // pass -INF if values can be negative
        for (int i = 1; i <= n; ++i) {
            sort(ys[i].begin(), ys[i].end());
            ys[i].erase(unique(ys[i].begin(), ys[i].end()), ys[i].end());
            f[i].assign(ys[i].size() + 1, def_val);
        }
    }
    void update(int x, int y, long long val) {
        for (int i = x; i <= n; i += i & -i) {
            int j = (int)(lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin()) + 1;
            for (; j <= (int)ys[i].size(); j += j & -j) f[i][j] = max(f[i][j], val);
        }
    }
    long long get(int x, int y, long long def_val = 0) const {
        long long res = def_val;
        for (int i = x; i >= 1; i -= i & -i) {
            int j = (int)(upper_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin());
            for (; j >= 1; j -= j & -j) res = max(res, f[i][j]);
        }
        return res;
    }
};
