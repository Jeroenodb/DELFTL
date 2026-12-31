#include "../utilities/template.h"

#include "../../content/geometry/PolygonCut.h"
#include "../utilities/genPolygon.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,10000) {
		auto ps = genPolygon(randIntPts(rand()%10 + 3, rand()%5 + 1));
		pt p = randIntPt(5), q = randIntPt(5);
		if (p == q) continue;
		auto res = polygonCut(ps, p, q);
		double area = 0;
		rep(i,0,sz(res)) {
			area += cross(res[i], res[(i+1)%sz(res)])/2;
			assert(ccw(p, q, res[i]) < 1e-8); // to the right of the line
		}
		// Large rectangle to the right of the line; |A n B| = |A| + |B| - |A u B|
		pt d = (q-p)/abs(q-p)*50.0, m = p, r = d*pt(0, -1);
		vector<pt> rect = {m-d, m-d+r, m+d+r, m+d};
		double expected = bruteUnion({ps})[0] + bruteUnion({rect})[0] - bruteUnion({ps, rect})[0];
		assert(abs(area - expected) < 1e-6);
	}
	cout<<"Tests passed!"<<endl;
}
