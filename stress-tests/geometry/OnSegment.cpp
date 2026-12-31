#include "../utilities/template.h"

#include "../../content/geometry/OnSegment.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,300000) {
		pt s = randIntPt(4), e = randIntPt(4), p = randIntPt(4);
		auto dist = [](pt a, pt b) { return hypot(a.X-b.X, a.Y-b.Y); };
		// equality in the triangle inequality
		assert(onSegment(s, e, p) == (dist(s, p) + dist(p, e) - dist(s, e) < 1e-9));
	}
	cout<<"Tests passed!"<<endl;
}
