const double PI = acos(-1);
const double EPS = 1e-8;
const double INF = 1e18;
typedef complex<double> P;
typedef vector<P> G;
struct L : public vector<P> {
	L(const P &a, const P &b) { push_back(a); push_back(b); }
	L() {}
};
struct C {
	P p;
	double r;
	C(const P &p, double r) : p(p) , r(r) {}
};
namespace std {bool operator<(const P &a, const P &b) {
	return real(a) != real(b) ? real(a) < real(b) : imag(a) < imag(b);
}}
double cross(const P &a, const P &b) { return imag(conj(a) * b); }
double dot(const P &a, const P &b) { return real(conj(a) * b); }
int ccw(P a, P b, P c) {
	b -= a;
	c -= a;
	if (cross(b, c) > EPS) return +1; // counter clockwise
	if (cross(b, c) < -EPS) return -1; // clockwise
	if (dot(b, c) < -EPS) return +2; // c--a--b on line
	if (abs(b) < abs(c) - EPS) return -2; // a--b--c on line
	return 0;
}
bool intersectLL(const L &l, const L &m) {
	return abs(cross(l[1] - l[0], m[1] - m[0])) > EPS ||
	       abs(cross(l[1] - l[0], m[0] - l[0])) < EPS; 
}
bool intersectLS(const L &l, const L &s) {
	double c1 = cross(l[1] - l[0], s[0] - l[0]), c2 = cross(l[1] - l[0], s[1] - l[0]);
	return !(c1 > EPS && c2 > EPS) && !(c1 < -EPS && c2 < -EPS);
}
bool intersectLP(const L &l, const P &p) {
	return abs(cross(l[1] - p, l[0] - p)) < EPS;
}
bool intersectSS(const L &s, const L &t) {
	return ccw(s[0], s[1], t[0]) * ccw(s[0], s[1], t[1]) <= 0 && ccw(t[0], t[1], s[0]) * ccw(t[0], t[1], s[1]) <= 0;
}
bool intersectSS2(const L &s, const L &t) {
	auto ok = [](const L &a, const L &b) {
		for (int i = 0; i < 2; i++) if (ccw(a[0], a[1], b[i]) == 0) {
			int c = ccw(a[0], a[1], b[!i]);
			if (abs(a[0] - b[i]) < EPS) { if (c != -2 && c) return false; }
			else if (abs(a[1] - b[i]) < EPS) { if (c != 2 && c) return false; }
			else if (abs(c) == 1) return false;
		}
		return true;
	};
	return ok(s, t) && ok(t, s) && intersectSS(s, t);
}
bool intersectSP(const L &s, const P &p) {
	return abs(s[0] - p) + abs(s[1] - p) - abs(s[1] - s[0]) < EPS;
}
P projection(const L &l, const P &p) {
	double t = dot(p - l[0], l[0] - l[1]) / norm(l[0] - l[1]);
	return l[0] + t * (l[0] - l[1]);
}
P reflection(const L &l, const P &p) {
    return p + P(2, 0) * (projection(l, p) - p);
}
double distanceLP(const L &l, const P &p) { return abs(p - projection(l, p)); }
double distanceLL(const L &l, const L &m) { return intersectLL(l, m) ? 0 : distanceLP(l, m[0]); }
double distanceLS(const L &l, const L &s) {
	if (intersectLS(l, s)) return 0;
	return min(distanceLP(l, s[0]), distanceLP(l, s[1]));
}
double distanceSP(const L &s, const P &p) {
	const P r = projection(s, p);
	if (intersectSP(s, r)) return abs(r - p);
	return min(abs(s[0] - p), abs(s[1] - p));
}
double distanceSS(const L &s, const L &t) {
	if (intersectSS(s, t)) return 0;
	return min(min(distanceSP(s, t[0]), distanceSP(s, t[1])), min(distanceSP(t, s[0]), distanceSP(t, s[1])));
}
double area(const G &g) {
	double A = 0;
	for (int i = 0; i < g.size(); ++i) A += cross(g[i], nxt(g, i));
	return abs(A / 2);
}
P centroid(const vector<P> &v) {
	double S = 0;
	P res = P(0, 0);
	for (int i = 0; i < v.size(); i++) {
		P p = nxt(v, i);
		double tmp = cross(v[i], p);
		S += tmp;
		res += (v[i] + p) * tmp;
	}
	return res / (6 * (S / 2));
}
double min_manhattanSP(const L &l, const P &p) {
	double res = INF;
	L xl = L(p, p + P(1, 0)), yl = L(p, p + P(0, 1));
	if (abs(l[1].imag() - l[0].imag()) > EPS && intersectLS(xl, l))
		res = min(res, abs(p - crosspoint(xl, l)));
	if (abs(l[1].real() - l[0].real()) > EPS && intersectLS(yl, l))
		res = min(res, abs(p - crosspoint(yl, l)));
	res = min(res, abs(l[0].real() - p.real()) + abs(l[0].imag() - p.imag()));
	res = min(res, abs(l[1].real() - p.real()) + abs(l[1].imag() - p.imag()));
	return res;
}
bool convex_contain(const G &g, const P &p) {
	int n = g.size();
	if (n == 0) return 0;
	if (n == 1) return abs(g[0] - p) < EPS;
	if (n == 2) return intersectSP(L(g[0], g[1]), p);
	if (cross(g[1] - g[0], p - g[0]) < -EPS || cross(g[n - 1] - g[0], p - g[0]) > EPS) return 0;
	int lo = 1, hi = n - 1;
	while (hi - lo > 1) {
		int mid = (lo + hi) >> 1;
		(cross(g[mid] - g[0], p - g[0]) >= 0 ? lo : hi) = mid;
	}
	if (abs(cross(g[hi] - g[lo], g[0] - g[lo])) <= EPS)
		return intersectSP(L(g[0], g[lo]), p) || intersectSP(L(g[0], g[hi]), p);
	return cross(g[hi] - g[lo], p - g[lo]) >= -EPS;
}
bool separated(const G &a, const G &b) {
	int n = a.size(), m = b.size(), j = 0, steps = 0;
	P e = a[1] - a[0], normal = e * P(0, -1);
	for (int k = 1; k < m; ++k) if (dot(b[k], normal) < dot(b[j], normal)) j = k;
	for (int i = 0; i < n; ++i) {
		e = a[(i + 1) % n] - a[i]; normal = e * P(0, -1);
		while (steps < m && dot(b[(j + 1) % m] - b[0], normal) < dot(b[j] - b[0], normal)) j = (j + 1) % m, ++steps;
		if (dot(b[j] - a[i], normal) > EPS) return true;
	}
	return false;
}
bool intersectGG(const G &a, const G &b) {
	if (a.empty() || b.empty()) return false;
	if (a.size() == 1) return convex_contain(b, a[0]);
	if (b.size() == 1) return convex_contain(a, b[0]);
	if (a.size() == 2 || b.size() == 2) {
		const G &s = a.size() == 2 ? a : b, &g = a.size() == 2 ? b : a;
		if (g.size() == 2) return intersectSS(L(s[0], s[1]), L(g[0], g[1]));
		if (convex_contain(g, s[0]) || convex_contain(g, s[1])) return true;
		for (int i = 0; i < g.size(); ++i) if (intersectSS(L(s[0], s[1]), L(g[i], nxt(g, i)))) return true;
		return false;
	}
	return !separated(a, b) && !separated(b, a);
}
L bisector(const P &a, const P &b) {
	P A = (a + b) * P(0.5, 0);
	return L(A, A + (b - a) * P(0, 1));
}
double angle(const P &a, const P &b) {
	double ret = arg(b) - arg(a);
	return (ret >= 0) ? ret : ret + 2 * PI;
}
double angle2(const P &a, const P &b) { return min(angle(a, b), angle(b, a)); }
P rotate(P p, double ang) { return p * P(cos(ang), sin(ang)); }
L rotate(L l, double ang) { return L(rotate(l[0], ang), rotate(l[1], ang)); }
int intersectCL(const C &c, const L &l, vector<P> &res) {
    P pr = projection(l, c.p);
    double d = abs(pr - c.p);
    if (d > c.r + EPS) return 0;
    if (abs(d - c.r) < EPS) {
        res.push_back(pr);
        return 1;
    }
    double len = abs(l[1] - l[0]);
    P dir = (l[1] - l[0]) / len;
    double h = sqrt(max(0.0, c.r * c.r - d * d));
    res.push_back(pr + dir * h);
    res.push_back(pr - dir * h);
    return 2;
}
int intersectCC(const C &c1, const C &c2, vector<P> &res) {
    double d = abs(c2.p - c1.p);
    if (d < EPS) {
        if (abs(c1.r - c2.r) < EPS) return -1;
        return 0;
    }
    if (d > c1.r + c2.r + EPS) return 0;
    if (d < fabs(c1.r - c2.r) - EPS) return 0;
    double a = (c1.r*c1.r - c2.r*c2.r + d*d) / (2.0 * d);
    P mid = c1.p + (c2.p - c1.p) * (a / d);
    P perp = (c2.p - c1.p) * P(0, 1);
    L line(mid - perp, mid + perp);
    return intersectCL(c1, line, res);
}
vector<L> tangentCC(const C &c1, const C &c2) {
    vector<L> res;
    P p1 = c1.p, p2 = c2.p;
    double r1 = c1.r, r2 = c2.r;
    double d = abs(p2 - p1);
    if (d < EPS) return res;
    P u = (p2 - p1) / d;
    for (int s = -1; s <= 1; s += 2) {
        double r = (r1 - s * r2) / d;
        if (r * r > 1 + EPS) continue;
        double h = sqrt(max(0.0, 1 - r * r));
        P v = u * P(0, 1);
        if (h < EPS) {
            P t = p1 + u * (r1 * (r > 0 ? 1 : -1));
            res.push_back(L(t, t + v));
            continue;
        }
        for (int sign = -1; sign <= 1; sign += 2) {
            P dir = u * r + v * (h * sign);
            P t1 = p1 + dir * r1;
            P t2 = p2 + dir * (r2 * s);
            res.push_back(L(t1, t2));
        }
}
    return res;
}
