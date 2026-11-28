const int MOD = 998244353;
const int ROOT = 3; // Primitive root
void fft(vector<int> &a, bool invert) {
    int n = a.size();
    assert(n > 0 && (n & (n - 1)) == 0);
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len *= 2) {
        int wlen = powmod(ROOT, (MOD - 1) / len);
        for (int i = 0; i < n; i += len) {
            int w = 1;
            for (int j = 0; j < len / 2; ++j) {
                int u = a[i + j];
                int v = a[i + j + len / 2] * w % MOD;
                a[i + j] = add(u, v);
                a[i + j + len / 2] = sub(u, v);
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        reverse(a.begin() + 1, a.end());
        int mul = inverse(n);
        for (auto &x : a) x = x * mul % MOD;
    }
}
