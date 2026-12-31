#include "../utilities/template.h"

#include "../../content/geometry/sideOf.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,300000) {
		pt s = randIntPt(5), e = randIntPt(5), p = randIntPt(5);
		if (s == e) continue;
		// Rotate and translate such that s -> e is the positive x-axis
		double h = ((p-s)/((e-s)/abs(e-s))).imag();
		assert(sideOf(s, e, p) == (h > 1e-9) - (h < -1e-9));
		double eps = rand()%100/20.0 + 1e-7;
		if (abs(abs(h) - eps) > 1e-9)
			assert(sideOf(s, e, p, eps) == (h > eps) - (h < -eps));
	}
	cout<<"Tests passed!"<<endl;
}
