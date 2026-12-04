// XOR Linear Basis over F_2 (up to 62 bits): O(B) per op.
// Usage: XorBasis xb; xb.insert(x); xb.can(x); xb.max_xor(); xb.kth_xor(k) [1-idx, 1st=0]; xb.merge(o);
// Note: min_xor(x) minimizes x^sub (incl 0); min non-zero XOR = lowest non-zero b[i] (0 if sz < n).
struct XorBasis {
    static const int B = 62;
    long long b[B]{};
    int sz = 0;
    bool insert(long long x) {
        for (int i = B - 1; i >= 0; --i) if ((x >> i) & 1) {
            if (!b[i]) { b[i] = x; ++sz; return true; }
            x ^= b[i];
        }
        return false;
    }
    bool can(long long x) const {
        for (int i = B - 1; i >= 0; --i) if ((x >> i) & 1) {
            if (!b[i]) return false;
            x ^= b[i];
        }
        return true;
    }
    long long max_xor(long long x = 0) const {
        for (int i = B - 1; i >= 0; --i) x = max(x, x ^ b[i]);
        return x;
    }
    long long min_xor(long long x = 0) const {
        for (int i = B - 1; i >= 0; --i) x = min(x, x ^ b[i]);
        return x;
    }
    // k-th smallest distinct XOR (1-indexed, 1st is 0); returns -1 if k > 2^sz
    long long kth_xor(unsigned long long k) const {
        if (--k >= (1ULL << sz)) return -1;
        long long v[B], p[B];
        memcpy(v, b, sizeof(b));
        for (int i = B - 1; i >= 0; --i) if (v[i])
            for (int j = i + 1; j < B; ++j) if ((v[j] >> i) & 1) v[j] ^= v[i];
        int cnt = 0;
        for (int i = 0; i < B; ++i) if (v[i]) p[cnt++] = v[i];
        long long res = 0;
        for (int i = 0; i < cnt; ++i) if ((k >> i) & 1) res ^= p[i];
        return res;
    }
    void merge(const XorBasis &o) {
        for (int i = 0; i < B; ++i) if (o.b[i]) insert(o.b[i]);
    }
};
