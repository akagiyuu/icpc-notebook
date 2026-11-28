const int OR = 0, AND = 1, XOR = 2;
void walsh(long long *a, int n, int tp, bool inv = false) {
	assert(n > 0 && (n & (n - 1)) == 0);
	for (int len = 1; len < n; len <<= 1)
		for (int i = 0; i < n; i += len << 1)
			for (int j = 0; j < len; ++j) {
				long long x = a[i + j], y = a[i + j + len];
				if (tp == OR) a[i + j + len] = inv ? y - x : x + y;
				else if (tp == AND) a[i + j] = inv ? x - y : x + y;
				else if (inv) a[i + j] = (x + y) / 2, a[i + j + len] = (x - y) / 2;
				else a[i + j] = x + y, a[i + j + len] = x - y;
			}
}
void walsh_transform(long long *ar, int n, int tp) { walsh(ar, n, tp, false); }
void inverse_walsh_transform(long long *ar, int n, int tp) { walsh(ar, n, tp, true); }
