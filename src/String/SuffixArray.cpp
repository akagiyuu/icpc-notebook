// Suffix Array + Kasai LCP: O(N log N). sa[0]=n (empty); lcp[i]=LCP(sa[i], sa[i-1]).
// Usage: SuffixArray sa(s); distinct substrs = n*(n+1)/2 - sum(lcp); LCP(i,j) = RMQ(rk[i]+1..rk[j]).
struct SuffixArray {
    vi sa, lcp;
    SuffixArray(const string &s, int lim = 256) {
        int n = sz(s) + 1, k = 0, a, b;
        vi x(all(s)), y(n), ws(max(n, lim));
        x.push_back(0);
        sa = lcp = y;
        iota(all(sa), 0);
        for (int j = 0, p = 0; p < n; j = max(1, j * 2), lim = p) {
            p = j; iota(all(y), n - j);
            rep(i, 0, n) if (sa[i] >= j) y[p++] = sa[i] - j;
            fill(all(ws), 0);
            rep(i, 0, n) ws[x[i]]++;
            rep(i, 1, lim) ws[i] += ws[i - 1];
            for (int i = n; i--;) sa[--ws[x[y[i]]]] = y[i];
            swap(x, y); p = 1; x[sa[0]] = 0;
            rep(i, 1, n) a = sa[i - 1], b = sa[i],
                x[b] = (y[a] == y[b] && y[a + j] == y[b + j]) ? p - 1 : p++;
        }
        for (int i = 0, j; i < n - 1; lcp[x[i++]] = k)
            for (k && k--, j = sa[x[i] - 1]; s[i + k] == s[j + k]; k++);
    }
};
