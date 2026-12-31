#include "../utilities/template.h"

#include "../../content/geometry/lineIntersection.h"
#include "../../content/geometry/lineDistance.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,300000) {
		pt a = randIntPt(5), b = randIntPt(5), c = randIntPt(5), d = randIntPt(5);
		if (a == b || c == d) continue; // not a line
		auto [cnt, p] = lineInter(a, b, c, d);
		double dc = lineDist(a, b, c), dd = lineDist(a, b, d);
		if (abs(dc - dd) > 1e-9) { // not parallel
			assert(cnt == 1);
			assert(abs(lineDist(a, b, p)) < 1e-9 && abs(lineDist(c, d, p)) < 1e-9);
		} else assert(cnt == (abs(dc) < 1e-9 ? -1 : 0) && p == pt(0, 0));
	}
	cout<<"Tests passed!"<<endl;
}
