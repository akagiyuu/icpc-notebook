G minkowski_sum(const G &A0, const G &B0) {
	G A = convex_hull(A0), B = convex_hull(B0);
	if (A.empty() || B.empty()) return {};
	int ia = min_element(A.begin(), A.end()) - A.begin();
	int ib = min_element(B.begin(), B.end()) - B.begin();
	int n = A.size(), m = B.size();
	G a(n), b(m);
	for (int i = 0; i < n; ++i) a[i] = A[(ia + i) % n];
	for (int j = 0; j < m; ++j) b[j] = B[(ib + j) % m];
	vector<P> r;
	r.reserve(n + m);
	r.push_back(a[0] + b[0]);
	int i = 0, j = 0;
	while (i < n && j < m) {
		P va = a[(i + 1) % n] - a[i], vb = b[(j + 1) % m] - b[j];
		double cr = cross(va, vb);
		if (abs(va) < EPS) { ++i; continue; }
		if (abs(vb) < EPS) { ++j; continue; }
		if (abs(cr) <= EPS && dot(va, vb) > EPS) r.push_back(r.back() + va + vb), ++i, ++j;
		else if (cr > 0) r.push_back(r.back() + va), ++i;
		else r.push_back(r.back() + vb), ++j;
	}
	while (i < n) r.push_back(r.back() + (a[(i + 1) % n] - a[i])), ++i;
	while (j < m) r.push_back(r.back() + (b[(j + 1) % m] - b[j])), ++j;
	if (r.size() > 1 && abs(r.front() - r.back()) < EPS) r.pop_back();
	return r;
}
