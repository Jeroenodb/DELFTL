#include "../utilities/template.h"

#include "../../content/geometry/PolygonArea.h"
#include "../../content/geometry/PolygonCenter.h"
#include "../utilities/genPolygon.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,10000) {
		auto ps = genPolygon(randIntPts(rand()%10 + 3, rand()%5 + 1));
		auto [a, mx, my] = bruteUnion({ps});
		assert(abs(polygonArea2<G>(ps)/2 - a) < 1e-8);
		if (a > 1e-3) assert(abs(polygonCenter(ps) - pt(mx/a, my/a)) < 1e-8);
		reverse(all(ps));
		assert(abs(polygonArea2<G>(ps)/2 + a) < 1e-8);
		if (a > 1e-3) assert(abs(polygonCenter(ps) - pt(mx/a, my/a)) < 1e-8);
	}
	cout<<"Tests passed!"<<endl;
}
