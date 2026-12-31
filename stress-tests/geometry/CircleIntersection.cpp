#include "../utilities/template.h"

#include "../../content/geometry/CircleIntersection.h"
#include "../utilities/randGeo.h"

int main() {
	srand(2);
	rep(it,0,300000) {
		pt a = randIntPt(6), b = randIntPt(6);
		int ra = rand() % 10, rb = rand() % 10;
		pair<pt, pt> out;
		bool ret = circleInter(a, b, ra, rb, out);
		int d2 = (int)norm(a-b), lo = (ra-rb)*(ra-rb), hi = (ra+rb)*(ra+rb);
		assert(ret == (a != b && lo <= d2 && d2 <= hi));
		if (!ret) continue;
		for (pt p : {out.first, out.second})
			assert(abs(abs(p-a) - ra) < 1e-7 && abs(abs(p-b) - rb) < 1e-7);
		// Two different points, unless the circles are tangent
		assert((abs(out.first - out.second) > 1e-3) == (lo < d2 && d2 < hi));
	}
	cout<<"Tests passed!"<<endl;
}
