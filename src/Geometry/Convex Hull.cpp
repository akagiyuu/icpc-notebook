G convex_hull(G ps) {
	if (ps.size() <= 1) return ps;
	sort(ps.begin(), ps.end());
	G a;
	for (auto &p : ps) if (a.empty() || abs(a.back() - p) > EPS) a.push_back(p);
	if (a.size() <= 1) return a;
	G h;
	for (auto p : a) {
		while (h.size() > 1 && cross(h.back() - h[h.size() - 2], p - h.back()) <= EPS) h.pop_back();
		h.push_back(p);
	}
	size_t t = h.size() + 1;
	for (int i = (int)a.size() - 2; i >= 0; --i) {
		while (h.size() >= t && cross(h.back() - h[h.size() - 2], a[i] - h.back()) <= EPS) h.pop_back();
		h.push_back(a[i]);
	}
	h.pop_back();
	return h;
}
