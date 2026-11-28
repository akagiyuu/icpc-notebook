// f[i] = c[i] + f[i - 1] * r[1] + ... + f[0] * r[i];
void cdq(int l, int R) {
	if (l >= R) return;
	if (l == R - 1) {
		f[l] = (f[l] + c[l]) % MOD;
		return;
	}
	int mid = (l + R) / 2;
	cdq(l, mid);
	auto prod = multiply(vector<int>(f + l, f + mid), vector<int>(r, r + (R - l)));
	for (int i = mid; i < R; i++) f[i] = (f[i] + prod[i - l]) % MOD;
	cdq(mid, R);
}
