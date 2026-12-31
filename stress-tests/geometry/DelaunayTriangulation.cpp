#include "../utilities/template.h"

#include "../../content/geometry/DelaunayTriangulation.h"
#include "../../content/geometry/ConvexHull.h"

typedef Point<ll> P;
// > 0 iff d is strictly inside the circle through a, b, c (ccw)
ll inCircle(P a, P b, P c, P d) {
	a = a-d, b = b-d, c = c-d;
	return a.dist2()*b.cross(c) + b.dist2()*c.cross(a) + c.dist2()*a.cross(b);
}

int main() {
	srand(1);
	int tested = 0;
	rep(it,0,30000) {
		int n = rand()%12 + 1;
		vector<P> ps;
		vector<Point<double>> ps2;
		vector<pt> ps3;
		rep(i,0,n) {
			int x = rand()%100 - 50, y = rand()%100 - 50;
			ps.emplace_back(x, y), ps2.emplace_back(x, y), ps3.emplace_back(x, y);
		}
		bool bad = false; // collinear or concyclic points are not supported
		rep(i,0,n) rep(j,0,i) {
			bad |= ps[i] == ps[j];
			rep(k,0,j) {
				bad |= ps[i].cross(ps[j], ps[k]) == 0;
				rep(l,0,k) bad |= inCircle(ps[i], ps[j], ps[k], ps[l]) == 0;
			}
		}
		if (bad) continue;
		tested++;

		ll area = 0;
		vi used(n);
		delaunay(ps2, [&](int i, int j, int k) {
			used[i] = used[j] = used[k] = 1;
			ll ar = ps[i].cross(ps[j], ps[k]);
			assert(ar > 0);
			area += ar;
			for (P p : ps) assert(inCircle(ps[i], ps[j], ps[k], p) <= 0);
		});
		if (n >= 3) assert(count(all(used), 1) == n);
		auto h = convexHull(ps3);
		rep(i,0,sz(h)) area -= (ll)cross(h[i], h[(i+1)%sz(h)]);
		assert(area == 0);
	}
	assert(tested > 1000);
	cout<<"Tests passed!"<<endl;
}
