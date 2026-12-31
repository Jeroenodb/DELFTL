#include "../utilities/template.h"

#include "geoLL.h"
#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/FastDelaunay.h"

// > 0 iff d is strictly inside the circle through a, b, c (ccw)
lll inCircle(P a, P b, P c, P d) {
	a = a-d, b = b-d, c = c-d;
	return (lll)norm(a)*cross(b,c) + (lll)norm(b)*cross(c,a) + (lll)norm(c)*cross(a,b);
}

void test(int its, int n, int lim, bool brute = true) {
	rep(it,0,its) {
		int N = brute ? rand()%n + 1 : n, xr = rand()%lim + 1, yr = rand()%lim + 1;
		set<P,PtCmp> s; // duplicates are not supported
		rep(i,0,N) {
			ll x = rand()%(2*xr) - xr, y = rand()%(2*yr) - yr;
			s.emplace(x, y);
		}
		vector<P> ps(all(s));
		shuffle(all(ps), mt19937(it));
		auto ret = triangulate(ps);
		assert(sz(ret) % 3 == 0);
		lll area = 0;
		set<P,PtCmp> used(all(ret));
		for (int i = 0; i < sz(ret); i += 3) {
			P a = ret[i], b = ret[i+1], c = ret[i+2];
			assert(ccw(a,b,c) > 0);
			area += ccw(a,b,c);
			if (brute) for (P p : ps) assert(inCircle(a, b, c, p) <= 0);
		}
		vector<pt> qs;
		for (P p : ps) qs.emplace_back(p.X, p.Y);
		auto h = convexHull(qs);
		if (sz(h) < 3) assert(ret.empty()); // all points on a line
		else assert(used == s);
		rep(i,0,sz(h)) area -= cross(h[i], h[(i+1)%sz(h)]);
		assert(area == 0);
	}
}

int main() {
	srand(2);
	test(20000, 20, 50);
	test(5000, 20, 3);
	test(5000, 20, 500000000);
	test(1, 50000, 20000, false);
	cout<<"Tests passed!"<<endl;
}
