// 1D Fenwick Tree (1-indexed [1..n]) with O(log N) lower_bound (requires non-negative vals)
struct BIT {
    int n;
    vector<long long> f;
    BIT(int _n = 0) : n(_n), f(_n + 1, 0) {}
    void add(int i, long long v) { for (; i <= n; i += i & -i) f[i] += v; }
    long long sum(int i) const { long long s = 0; for (; i > 0; i -= i & -i) s += f[i]; return s; }
    long long range(int l, int r) const { return l > r ? 0 : sum(r) - sum(l - 1); }
    int lower_bound(long long k) const { // smallest idx in [1..n] with sum(idx) >= k (n+1 if none)
        int pos = 0;
        for (int pw = 1 << __lg(max(1, n)); pw; pw >>= 1)
            if (pos + pw <= n && f[pos + pw] < k) { pos += pw; k -= f[pos]; }
        return pos + 1;
    }
};
// 1D Sparse Table RMQ (0-indexed [l, r]): O(N log N) build, O(1) query
template <class T = int>
struct SparseTable {
    vector<vector<T>> st;
    SparseTable(const vector<T> &a = {}) {
        int n = a.size(); if (!n) return;
        st.assign(__lg(n) + 1, vector<T>(n));
        st[0] = a;
        for (int k = 1; k < (int)st.size(); ++k)
            for (int i = 0; i + (1 << k) <= n; ++i)
                st[k][i] = min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
    }
    T query(int l, int r) const {
        int k = __lg(r - l + 1);
        return min(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
