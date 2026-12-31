#include "../utilities/template.h"

#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/PointInsideHull.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,100000) {
		int lim = rand()%8 + 1;
		auto h = convexHull(randIntPts(rand()%14 + 1, lim));
		int n = sz(h);
		rep(it2,0,10) {
			pt p = randIntPt(lim+1);
			bool in1 = n > 2, in2 = true; // strict, non-strict
			rep(i,0,n) {
				pt a = h[i], b = h[(i+1)%n];
				in1 &= ccw(a, b, p) > 0;
				in2 &= ccw(a, b, p) >= 0;
				if (n < 3) in2 &= in(a-p, b-p) <= 0;
			}
			assert(inHull(h, p, true) == in1);
			assert(inHull(h, p, false) == in2);
		}
	}
	cout<<"Tests passed!"<<endl;
}
