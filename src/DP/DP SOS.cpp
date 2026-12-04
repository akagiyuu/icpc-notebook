// SOS DP - Time: O(n * 2^n) | Space: O(2^n) | inv = 1: Mobius inversion
// - Count (x & y) == 0: query f[((1 << n) - 1) ^ x] after sos_sub(f, n, 0)
// - OR conv: sos_sub(a,n,0); sos_sub(b,n,0); c[i]=a[i]*b[i]; sos_sub(c,n,1);
// - AND conv: sos_sup(a,n,0); sos_sup(b,n,0); c[i]=a[i]*b[i]; sos_sup(c,n,1);
// - Submask enum O(3^n): for (int s = m; s; s = (s - 1) & m) {}
void sos_sub(vector<long long> &f, int n, bool inv = false) {
    for (int i = 0; i < n; ++i)
        for (int m = 0; m < (1 << n); ++m)
            if (m & (1 << i)) f[m] += (inv ? -1 : 1) * f[m ^ (1 << i)];
}
void sos_sup(vector<long long> &f, int n, bool inv = false) {
    for (int i = 0; i < n; ++i)
        for (int m = (1 << n) - 1; m >= 0; --m)
            if (!(m & (1 << i))) f[m] += (inv ? -1 : 1) * f[m ^ (1 << i)];
}
