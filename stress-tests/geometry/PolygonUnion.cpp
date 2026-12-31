#include "../utilities/template.h"

#include "../../content/geometry/PolygonUnion.h"
#include "../utilities/genPolygon.h"
#include "../utilities/randGeo.h"

void test(int its, int n, int k, int lim) {
	rep(it,0,its) {
		vector<vector<pt>> polys;
		vector<vector<P>> polys2;
		rep(i,0,n) {
			polys.push_back(genPolygon(randIntPts(rand()%k + 3, lim)));
			polys2.emplace_back();
			for (pt p : polys.back()) polys2.back().emplace_back(p.X, p.Y);
		}
		assert(abs(polyUnion(polys2) - bruteUnion(polys)[0]) < 1e-6);
	}
}

int main() {
	srand(1);
	test(2000, 2, 3, 2);
	test(2000, 2, 8, 2);
	test(500, 4, 5, 3);
	test(10, 5, 50, 5);
	cout<<"Tests passed!"<<endl;
}
