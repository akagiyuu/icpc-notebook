typedef complex<double> cd;
const double PI = acos(-1.0);
const int N = 1ll << 17;
vector<cd> roots;
void init_fft() {
	roots.resize(N >> 1);
	const double angle = 2.0 * PI / N;
	for (int i = 0; i < N / 2; ++i)
		roots[i] = cd(cos(i * angle), sin(i * angle));
}
void fft(vector<cd> &a, bool invert) {
	int n = a.size();
	if (n <= 1) return;
	for (int i = 1, j = 0; i < n; ++i) {
		int bit = n >> 1;
		for (; j & bit; bit >>= 1) j ^= bit;
		j ^= bit;
		if (i < j) swap(a[i], a[j]);
	}
	for (int len = 2; len <= n; len <<= 1) {
		int step = N / len, half = len >> 1;
		for (int i = 0; i < n; i += len) {
			for (int j = 0; j < half; ++j) {
				cd u = a[i + j], v = a[i + j + half] * roots[j * step];
				a[i + j] = u + v;
				a[i + j + half] = u - v;
			}
		}
	}
	if (invert) {
		reverse(a.begin() + 1, a.end());
		double inv_n = 1.0 / n;
		for (auto &x : a) x *= inv_n;
	}
}
