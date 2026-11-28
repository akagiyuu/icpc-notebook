G convex_cut(const G &g, const L &l) {
	G Q;
	for (int i = 0; i < g.size(); i++) {
		P A = g[i], B = nxt(g, i);
		int ca = ccw(l[0], l[1], A), cb = ccw(l[0], l[1], B);
		if (ca != -1) Q.push_back(A);
		if (ca * cb == -1) Q.push_back(crosspoint(L(A, B), l));
	}
	return Q;
}
G voronoi_cell(G g, const vector<P> &v, int s) {
	if (g.size() < 3) {
		for (int i = 0; i < v.size(); ++i) if (i != s) g = convex_cut(g, bisector(v[s], v[i]));
		return g;
	}
	vector<L> h;
	for (int i = 0; i < g.size(); ++i) h.emplace_back(g[i], nxt(g, i));
	for (int i = 0; i < v.size(); ++i) if (i != s && abs(v[i] - v[s]) > EPS) h.push_back(bisector(v[s], v[i]));
	auto half = [](P d) { return imag(d) > 0 || (imag(d) == 0 && real(d) >= 0) ? 0 : 1; };
	sort(h.begin(), h.end(), [&](const L &a, const L &b) {
		P u = a[1] - a[0], w = b[1] - b[0];
		return half(u) != half(w) ? half(u) < half(w) : cross(u, w) > 0;
	});
	vector<L> q;
	for (const L &l : h) {
		P d = l[1] - l[0];
		if (!q.empty() && cross(d, q.back()[1] - q.back()[0]) == 0 && dot(d, q.back()[1] - q.back()[0]) > 0) {
			if (cross(d, q.back()[0] - l[0]) > 0) q.back() = l;
		} else q.push_back(l);
	}
	deque<L> dq;
	auto inside = [](const L &l, const P &p) { return cross(l[1] - l[0], p - l[0]) >= -EPS; };
	auto meet = [](const L &a, const L &b) { return crosspoint(a, b); };
	for (const L &l : q) {
		while (dq.size() > 1 && !inside(l, meet(dq[dq.size() - 2], dq.back()))) dq.pop_back();
		while (dq.size() > 1 && !inside(l, meet(dq[0], dq[1]))) dq.pop_front();
		dq.push_back(l);
	}
	while (dq.size() > 2 && !inside(dq.front(), meet(dq[dq.size() - 2], dq.back()))) dq.pop_back();
	while (dq.size() > 2 && !inside(dq.back(), meet(dq[0], dq[1]))) dq.pop_front();
	if (dq.size() < 3) return {};
	G res;
	for (int i = 0; i < dq.size(); ++i) {
		if (abs(cross(dq[i][1] - dq[i][0], dq[(i + 1) % dq.size()][1] - dq[(i + 1) % dq.size()][0])) < EPS) return {};
		res.push_back(meet(dq[i], dq[(i + 1) % dq.size()]));
	}
	return res;
}
