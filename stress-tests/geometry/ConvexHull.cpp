#include "../utilities/template.h"

#include "../../content/geometry/ConvexHull.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	assert(convexHull({}).empty());
	rep(it,0,100000) {
		auto ps = randIntPts(rand()%12 + 1, rand()%6 + 1);
		auto h = convexHull(ps);
		int n = sz(h);
		set<pt, PtCmp> s(all(ps)), t(all(h));
		assert(sz(t) == n); // no duplicates
		for (pt p : h) assert(s.count(p));
		bool line = true;
		for (pt p : s) line &= ccw(*s.begin(), *s.rbegin(), p) == 0;
		if (line) assert(t == (set<pt, PtCmp>{*s.begin(), *s.rbegin()}));
		else {
			assert(n >= 3);
			rep(i,0,n) { // everything is to the left of each side, only the ends touch
				pt a = h[i], b = h[(i+1)%n];
				for (pt p : s) assert(ccw(a, b, p) > 0 || (ccw(a, b, p) == 0 && in(a-p, b-p) <= 0));
				assert(ccw(a, b, h[(i+2)%n]) > 0);
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
