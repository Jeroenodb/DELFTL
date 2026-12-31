#include "../utilities/template.h"

#include "geoLL.h"
#include "../../content/geometry/InsidePolygon.h"
#include "../../content/geometry/LineInPolygon.h"
#include "../../content/geometry/SegmentIntersection.h"
#include "../utilities/genPolygon.h"

struct Frac {
	ll n, d; // d > 0
	bool operator<(Frac o) const { return n*o.d < o.n*d; }
};
bool operator==(Frac a, Frac b) { return a.n*b.d == b.n*a.d; }
Frac mid(Frac a, Frac b) { return {a.n*b.d + b.n*a.d, 2*a.d*b.d}; }

// Cuts the line at every point where it meets an edge, and tests the middle of each piece.
vector<pair<Frac, Frac>> brute(vector<pt> p, pt a, pt b) {
	vector<Frac> cuts;
	rep(i,0,sz(p)) {
		pt u = p[i], v = p[(i+1) % sz(p)];
		ll c = cross(b-a, u-a), e = cross(b-a, v-a), s = in(b-a, u-a), t = in(b-a, v-a);
		if (!c) cuts.push_back({s, 1});
		if (!e) cuts.push_back({t, 1});
		if (sgn(c) * sgn(e) < 0) cuts.push_back({(s*e - t*c) * sgn(e-c), abs(e-c)});
	}
	sort(all(cuts));
	vector<pair<Frac, Frac>> res;
	rep(i,1,sz(cuts)) if (cuts[i-1] < cuts[i]) {
		Frac m = mid(cuts[i-1], cuts[i]);
		ll d = m.d * norm(b-a), n = m.n; // the point a + (b-a)*n/d, multiplied by d
		vector<pt> q;
		for (pt x : p) q.push_back(x * d);
		if (!inPolygon(q, a*d + (b-a)*n, false)) continue;
		if (sz(res) && res.back().second == cuts[i-1]) res.back().second = cuts[i];
		else res.push_back({cuts[i-1], cuts[i]});
	}
	return res;
}

// The simpler test for shortest paths: nothing may touch the segment, except at its ends.
bool simpleVisible(vector<pt>& p, int i, int j) {
	int n = sz(p);
	if ((i+1) % n == j || (j+1) % n == i) return 1;
	rep(k,0,n) {
		int l = (k+1) % n;
		if (k == i || k == j || l == i || l == j) continue;
		if (sz(segInter(p[i], p[j], p[k], p[l]))) return 0;
	}
	vector<pt> q;
	for (pt x : p) q.push_back(x * 2LL);
	return inPolygon(q, p[i] + p[j], false);
}
void testShortestPaths(vector<pt>& p) {
	int n = sz(p);
	vector<vector<double>> d[2];
	rep(t,0,2) {
		d[t].assign(n, vector<double>(n, 1e9));
		rep(i,0,n) rep(j,0,n) if (i != j) {
			bool edge = (i+1) % n == j || (j+1) % n == i;
			if (t ? simpleVisible(p, i, j) : edge || segmentInPolygon(p, p[i], p[j]))
				d[t][i][j] = sqrt(norm(p[i] - p[j]));
		}
		rep(k,0,n) rep(i,0,n) rep(j,0,n) d[t][i][j] = min(d[t][i][j], d[t][i][k] + d[t][k][j]);
	}
	rep(i,0,n) rep(j,0,n) assert(abs(d[0][i][j] - d[1][i][j]) < 1e-9);
}

// Is direction d at vertex i inside the angle of the (ccw) polygon, or along an edge?
bool inAngle(vector<pt>& p, int i, pt d) {
	int n = sz(p);
	pt u = p[(i+n-1) % n] - p[i], w = p[(i+1) % n] - p[i];
	if (cross(w, u) > 0 || (cross(w, u) == 0 && in(w, u) < 0)) return cross(w, d) >= 0 && cross(d, u) >= 0;
	return !(cross(u, d) > 0 && cross(d, w) > 0);
}
// How far can the segment from vertex i to vertex j continue after j? In multiples of its length.
double extend(vector<pt>& p, int i, int j) {
	pt a = p[j], d = p[j] - p[i];
	double res = 1e18;
	rep(k,0,sz(p)) {
		pt u = p[k] - a, v = p[(k+1) % sz(p)] - a;
		ll c = cross(d, u), e = cross(d, v), s = in(d, u), t = in(d, v);
		if (sgn(c) * sgn(e) < 0) {
			double x = (s + (t-s) * ((double)c / (c-e))) / norm(d);
			if (x > 1e-9) res = min(res, x);
		}
		if (!c && s >= 0 && !inAngle(p, k, d)) res = min(res, (double)s / norm(d));
	}
	return res;
}
void testLongest(vector<pt> p) {
	ll area = 0;
	rep(i,0,sz(p)) area += cross(p[i], p[(i+1) % sz(p)]);
	if (area < 0) reverse(all(p));
	double best = 0, best2 = 0;
	rep(i,0,sz(p)) rep(j,0,i) {
		double len = sqrt(norm(p[i] - p[j]));
		for (auto [l, r] : lineInPolygon(p, p[i], p[j])) best = max(best, (r - l) * len);
		if (simpleVisible(p, i, j)) best2 = max(best2, (1 + extend(p, i, j) + extend(p, j, i)) * len);
	}
	assert(abs(best - best2) < 1e-9);
}

int main() {
	int inside = 0, total = 0;
	rep(it,0,60000) {
		int n = rand() % 9 + 3, c = rand() % 5 + 2; // few coordinates: many touching cases
		vector<pt> pts;
		rep(i,0,n) pts.push_back(pt(rand() % c, rand() % c));
		sort(all(pts), comp);
		pts.resize(unique(all(pts)) - pts.begin());
		if (sz(pts) < 3) continue;
		vector<pt> p = genPolygon(pts);
		ll area = 0;
		rep(i,0,sz(p)) area += cross(p[i], p[(i+1) % sz(p)]);
		if (sz(p) < 3 || !area) continue;
		if (rand() % 2) reverse(all(p));
		if (it % 4 == 0) testShortestPaths(p), testLongest(p);
		rep(q,0,4) {
			pt a = p[rand() % sz(p)], b = p[rand() % sz(p)];
			if (rand() % 2) a = pt(rand() % c, rand() % c), b = pt(rand() % c, rand() % c);
			if (a == b) continue;
			auto want = brute(p, a, b);
			auto have = lineInPolygon(p, a, b);
			assert(sz(have) == sz(want));
			auto same = [&](double x, Frac y) { return abs(x - (double)y.n / y.d / norm(b-a)) < 1e-9; };
			rep(i,0,sz(want)) assert(same(have[i].first, want[i].first) && same(have[i].second, want[i].second));
			bool ok = 0;
			for (auto [l, r] : want) ok |= !(Frac{0, 1} < l) && !(r < Frac{norm(b-a), 1});
			assert(segmentInPolygon(p, a, b) == ok);
			assert(segmentInPolygon(p, b, a) == ok);
			inside += ok, total++;
		}
	}
	assert(inside > total / 10 && inside < total * 9 / 10);
	{ // World Finals 2017 A, Airport Construction, first example
		vector<pt> p = {pt(0,20), pt(40,0), pt(40,20), pt(70,50), pt(50,70), pt(30,50), pt(0,50)};
		double best = 0;
		for (pt a : p) for (pt b : p) if (a != b) for (auto [l, r] : lineInPolygon(p, a, b))
			best = max(best, (r - l) * sqrt(norm(b-a)));
		assert(abs(best - 76.157731059) < 1e-6);
	}
	{ // large coordinates
		const ll C = 100000;
		vector<pt> p = {pt(-C,-C), pt(C,-C), pt(C,C), pt(0,1-C), pt(-C,C)};
		assert(!segmentInPolygon(p, pt(-C,C), pt(C,C)));
		assert(segmentInPolygon(p, pt(-C,1-C), pt(C,1-C)));
		assert(!segmentInPolygon(p, pt(-C,2-C), pt(C,2-C)));
	}
	cout<<"Tests passed!"<<endl;
}
