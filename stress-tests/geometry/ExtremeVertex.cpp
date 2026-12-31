#include "../utilities/template.h"

#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/ExtremeVertex.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,100000) {
		int lim = rand()%15 + 1;
		auto h = convexHull(randIntPts(rand()%30 + 1, lim));
		rep(it2,0,10) {
			pt dir = randIntPt(5);
			if (dir == pt(0, 0)) continue;
			G best = in(h[0], dir);
			for (pt p : h) best = max(best, in(p, dir));
			int i = extrVertex(h, dir);
			assert(0 <= i && i < sz(h) && in(h[i], dir) == best);
		}
	}
	cout<<"Tests passed!"<<endl;
}
