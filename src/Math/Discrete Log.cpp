// Requires m > 0 and gcd(a, m) == 1.
int discrete_log(int a, int b, int m) {
	a = (a % m + m) % m; b = (b % m + m) % m;
	int n = sqrt(m) + 1, an = 1;
	for (int i = 0; i < n; ++i) an = an * a % m;
	unordered_map<int, int> vals; vals.reserve(n + 1);
	for (int q = 0, cur = b; q <= n; ++q, cur = cur * a % m) vals[cur] = q;
	for (int p = 1, cur = 1; p <= n; ++p) {
		cur = cur * an % m;
		if (auto it = vals.find(cur); it != vals.end()) return n * p - it->second;
	}
	return -1;
}
