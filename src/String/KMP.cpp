// KMP prefix function, KMP Automaton (states 0..n, safe after full match), & Z-function
vi pi(const string &s) {
    vi p(sz(s));
    rep(i, 1, sz(s)) {
        int g = p[i - 1];
        while (g && s[i] != s[g]) g = p[g - 1];
        p[i] = g + (s[i] == s[g]);
    }
    return p;
}
vector<array<int, 26>> kmp_automaton(const string &s) {
    int n = sz(s);
    vi p = pi(s);
    vector<array<int, 26>> aut(n + 1);
    for (int i = 0; i <= n; ++i)
        for (int c = 0; c < 26; ++c) {
            if (i > 0 && (i == n || s[i] != 'a' + c)) aut[i][c] = aut[p[i - 1]][c];
            else aut[i][c] = i + (i < n && s[i] == 'a' + c);
        }
    return aut;
}
vi match(const string &s, const string &pat) {
    vi p = pi(pat + '\0' + s), res;
    rep(i, sz(p) - sz(s), sz(p)) if (p[i] == sz(pat)) res.emb(i - 2 * sz(pat));
    return res;
}
// z[i] = LCP(s, s[i..]) for i > 0 (z[0] = 0)
vi z_func(const string &s) {
    int n = sz(s);
    vi z(n);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}
