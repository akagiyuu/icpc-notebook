// Wavelet Tree (static 1-indexed [l, r]): O(N log V) build, O(log V) query.
// Usage: WaveletTree wt(a, lo, hi); // a is 1-idx in [lo, hi] (not mutated)
// Queries: kth(l,r,k) [1-idx], lte(l,r,k) [<=k], count(l,r,k) [==k], sum_lte(l,r,k).
struct WaveletTree {
    int lo, hi;
    WaveletTree *L = nullptr, *R = nullptr;
    vector<int> b;
    vector<long long> ps;
    WaveletTree(vector<int> a, int _lo, int _hi) { init(a.begin() + 1, a.end(), _lo, _hi); }
    WaveletTree(vector<int>::iterator from, vector<int>::iterator to, int _lo, int _hi) {
        init(from, to, _lo, _hi);
    }
    ~WaveletTree() { delete L; delete R; }
    void init(vector<int>::iterator from, vector<int>::iterator to, int _lo, int _hi) {
        lo = _lo; hi = _hi;
        if (from >= to || lo == hi) return;
        int mid = (int)(lo + (((long long)hi - lo) >> 1));
        auto f = [mid](int x) { return x <= mid; };
        b.reserve(to - from + 1); ps.reserve(to - from + 1);
        b.push_back(0); ps.push_back(0);
        for (auto it = from; it != to; ++it) {
            b.push_back(b.back() + f(*it));
            ps.push_back(ps.back() + (f(*it) ? *it : 0));
        }
        auto piv = stable_partition(from, to, f);
        L = new WaveletTree(from, piv, lo, mid);
        R = new WaveletTree(piv, to, mid + 1, hi);
    }
    int kth(int l, int r, int k) const { // 1-indexed k-th smallest
        if (l > r) return 0;
        if (lo == hi) return lo;
        int inLeft = b[r] - b[l - 1];
        if (k <= inLeft) return L->kth(b[l - 1] + 1, b[r], k);
        return R->kth(l - b[l - 1], r - b[r], k - inLeft);
    }
    int lte(int l, int r, int k) const { // count <= k
        if (l > r || k < lo) return 0;
        if (hi <= k) return r - l + 1;
        return L->lte(b[l - 1] + 1, b[r], k) + R->lte(l - b[l - 1], r - b[r], k);
    }
    int count(int l, int r, int k) const { // count == k
        if (l > r || k < lo || k > hi) return 0;
        if (lo == hi) return r - l + 1;
        int mid = (int)(lo + (((long long)hi - lo) >> 1));
        if (k <= mid) return L->count(b[l - 1] + 1, b[r], k);
        return R->count(l - b[l - 1], r - b[r], k);
    }
    long long sum_lte(int l, int r, int k) const { // sum of elements <= k
        if (l > r || k < lo) return 0;
        if (lo == hi) return 1LL * (r - l + 1) * lo;
        int mid = (int)(lo + (((long long)hi - lo) >> 1));
        if (k <= mid) return L->sum_lte(b[l - 1] + 1, b[r], k);
        return (ps[r] - ps[l - 1]) + R->sum_lte(l - b[l - 1], r - b[r], k);
    }
};
