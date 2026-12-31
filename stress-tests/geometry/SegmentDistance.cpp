#include "../utilities/template.h"

#include "../../content/geometry/SegmentDistance.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,300000) {
		int lim = it % 2 ? 4 : 1000;
		pt s = randIntPt(lim), e = randIntPt(lim), p = randIntPt(lim);
		double d = min(abs(p-s), abs(p-e));
		if (s != e) { // Rotate and translate such that s -> e is the positive x-axis
			pt q = (p-s)/((e-s)/abs(e-s));
			if (q.X >= 0 && q.X <= abs(e-s)) d = abs(q.Y);
		}
		assert(abs(segDist(s, e, p) - d) < 1e-9);
	}
	cout<<"Tests passed!"<<endl;
}
