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
	for (int i = 0; i < v.size(); i++)
		if (i != s) g = convex_cut(g, bisector(v[s], v[i]));
	return g;
}
