#include "../utilities/template.h"

#include "../../content/geometry/InsidePolygon.h"
#include "../utilities/genPolygon.h"
#include "../utilities/randGeo.h"

void test(int its, int n, int lim) {
	rep(it,0,its) {
		auto poly = genPolygon(randIntPts(n, lim));
		if (sz(poly) < 3) continue;
		rep(it2,0,50) {
			pt p = randIntPt(lim);
			double angle = 0; // winding number * 2pi
			bool edge = false;
			rep(i,0,sz(poly)) {
				pt a = poly[i] - p, b = poly[(i+1)%sz(poly)] - p;
				edge |= cross(a, b) == 0 && min(a.X, b.X) <= 0 && max(a.X, b.X) >= 0
					&& min(a.Y, b.Y) <= 0 && max(a.Y, b.Y) >= 0;
				angle += atan2(cross(a, b), in(a, b));
			}
			assert(inPolygon(poly, p, true) == (!edge && abs(angle) > 1));
			assert(inPolygon(poly, p, false) == (edge || abs(angle) > 1));
		}
	}
}
int main() {
	srand(1);
	test(3000, 5, 2);
	test(3000, 20, 3);
	test(20, 1000, 50);
	cout<<"Tests passed!"<<endl;
}
