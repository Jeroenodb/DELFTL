#include "../utilities/template.h"

#include "../../content/geometry/ConvexHullIndices.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	assert(hullIndices({}).empty());
	int lines = 0;
	rep(it,0,100000) {
		auto ps = randIntPts(rand()%12 + 1, rand()%6 + 1);
		sort(all(ps), comp);
		ps.erase(unique(all(ps)), ps.end()); // the points must be distinct
		bool line = true;
		for (pt p : ps) line &= ccw(ps[0], ps.back(), p) == 0;
		random_shuffle(all(ps));
		int n = sz(ps);
		// A point is on the hull iff some line through it and another point has
		// all points on one side.
		set<int> want;
		rep(i,0,n) {
			bool on = n == 1;
			rep(j,0,n) if (i != j) {
				bool side = true;
				for (pt r : ps) side &= ccw(ps[i], ps[j], r) >= 0;
				on |= side;
			}
			if (on) want.insert(i);
		}
		vi h = hullIndices(ps);
		assert(sz(h) == sz(want) && set<int>(all(h)) == want);
		if (line) {
			lines++;
			rep(i,1,n) assert(comp(ps[h[i-1]], ps[h[i]]));
		} else rep(i,0,sz(h)) { // consecutive points, in ccw order
			pt a = ps[h[i]], b = ps[h[(i+1)%sz(h)]];
			for (pt r : ps) {
				assert(ccw(a, b, r) >= 0);
				if (r != a && r != b) assert(ccw(a, b, r) > 0 || in(a-r, b-r) > 0);
			}
		}
	}
	assert(lines > 1000);
	cout<<"Tests passed!"<<endl;
}
