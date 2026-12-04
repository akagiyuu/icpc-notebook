// Manacher's Algorithm: O(N) palindrome radii.
// p[0][i] = even half-len (center i-1|i); p[1][i] = odd half-len (center i).
// Check s[l..r] pal: len=r-l+1; (len&1 ? p[1][(l+r)/2]*2+1 : p[0][(l+r+1)/2]*2) >= len.
array<vi, 2> manacher(const string &s) {
    int n = sz(s);
    array<vi, 2> p = {vi(n + 1), vi(n)};
    rep(z, 0, 2) for (int i = 0, l = 0, r = 0; i < n; ++i) {
        int t = r - i + !z;
        if (i < r) p[z][i] = min(t, p[z][l + t]);
        int L = i - p[z][i], R = i + p[z][i] - !z;
        while (L >= 1 && R + 1 < n && s[L - 1] == s[R + 1]) p[z][i]++, L--, R++;
        if (R > r) l = L, r = R;
    }
    return p;
}
