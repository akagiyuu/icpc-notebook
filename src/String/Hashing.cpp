// Double Rolling Hash (0-indexed [l, r)): O(N) build, O(1) query.
// Usage: PolyHash ph(s); uint64_t h = ph.get(l, r); // hash of s[l..r-1]
struct PolyHash {
    static constexpr uint64_t M1 = 1000000007ULL, M2 = 1000000009ULL;
    static uint64_t B1, B2;
    vector<uint64_t> h1, h2, p1, p2;
    static void initBase() {
        if (B1) return;
        mt19937_64 r(chrono::steady_clock::now().time_since_epoch().count());
        B1 = uniform_int_distribution<uint64_t>(256, M1 - 2)(r);
        B2 = uniform_int_distribution<uint64_t>(256, M2 - 2)(r);
    }
    PolyHash(const string &s = "") { init(s); }
    void init(const string &s) {
        initBase();
        int n = s.size();
        h1.assign(n + 1, 0); h2.assign(n + 1, 0);
        p1.assign(n + 1, 1); p2.assign(n + 1, 1);
        for (int i = 0; i < n; ++i) {
            uint64_t c = (unsigned char)s[i] + 1;
            h1[i + 1] = (h1[i] * B1 + c) % M1;
            h2[i + 1] = (h2[i] * B2 + c) % M2;
            p1[i + 1] = (p1[i] * B1) % M1;
            p2[i + 1] = (p2[i] * B2) % M2;
        }
    }
    uint64_t get(int l, int r) const { // hash of s[l..r-1]
        uint64_t x1 = (h1[r] + M1 - h1[l] * p1[r - l] % M1) % M1;
        uint64_t x2 = (h2[r] + M2 - h2[l] * p2[r - l] % M2) % M2;
        return (x1 << 32) | x2;
    }
};
uint64_t PolyHash::B1 = 0, PolyHash::B2 = 0;
