#include "../utilities/template.h"
#include "../utilities/randGeo.h"

#include "../../content/geometry/lineDistance.h"
#include "../../content/geometry/CircleLine.h"

int main() {
	srand(1);
	{
		auto res = circleLine(pt(0, 0), 1, pt(-1, -1), pt(1, 1));
		assert(res.size() == 2);
		assert(abs(res[1]-pt(sqrt(2)/2, sqrt(2)/2)) < 1e-8);
	}
	{
		auto res = circleLine(pt(0, 0), 1, pt(-5,  1), pt(5, 1));
		assert(res.size() == 1);
		assert(abs(res[0]-pt(0,1)) < 1e-8);
	}
	{
		auto res = circleLine(pt(4, 4), 1, pt(0,  0), pt(5, 0));
		assert(res.size() == 0);
	}
	rep(it,0,300000) {
		pt a = randIntPt(5), b = randIntPt(5), c = randIntPt(5);
		if (a == b) continue; // Not a well defined line
		int r2 = rand() % 49;
		double r = sqrt(r2);
		vector<pt> points = circleLine(c, r, a, b);

		// Exact comparison of the radius and the distance to the line. When tangent,
		// the number of points depends on rounding.
		ll s = (ll)ccw(a, b, c), diff = r2*(ll)norm(b-a) - s*s;
		if (diff) assert(sz(points) == (diff > 0 ? 2 : 0));
		for (pt p : points) {
			assert(abs(abs(p - c) - r) < 1e-6);
			assert(abs(lineDist(a, b, p)) < 1e-6);
		}
		if (diff > 0) assert(in(points[1] - points[0], b - a) > 0); // ordered
	}
	cout<<"Tests passed!"<<endl;
}
