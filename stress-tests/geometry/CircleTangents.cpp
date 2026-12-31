#include "../utilities/template.h"

#include "../../content/geometry/CircleTangents.h"
#include "../../content/geometry/lineDistance.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,300000) {
		pt c1 = randIntPt(5), c2 = randIntPt(5);
		int r1 = rand()%7, r2 = rand()%7;
		for (int s : {-1, 1}) { // internal, external
			auto tans = tangents(c1, r1, c2, s * r2);
			int h2 = (int)norm(c1-c2) - (r1-s*r2)*(r1-s*r2);
			assert(sz(tans) == (c1 == c2 || h2 < 0 ? 0 : h2 ? 2 : 1));
			for (auto [p, q] : tans) {
				// on the circles, and at the right distance from each other
				assert(abs(abs(p-c1) - r1) < 1e-8 && abs(abs(q-c2) - r2) < 1e-8);
				assert(abs(abs(p-q) - sqrt(h2)) < 1e-7);
				if (!h2) continue;
				double d1 = lineDist(p, q, c1), d2 = lineDist(p, q, c2);
				assert(abs(abs(d1)-r1) < 1e-8 && abs(abs(d2)-r2) < 1e-8);
				if (r1 && r2) assert((d1*d2 > 0) == (s > 0)); // side of the centers
			}
			if (h2 && sz(tans) && (r1 || r2))
				assert(abs(tans[0].first - tans[1].first) + abs(tans[0].second - tans[1].second) > 1e-3);
		}
	}
	cout<<"Tests passed!"<<endl;
}
