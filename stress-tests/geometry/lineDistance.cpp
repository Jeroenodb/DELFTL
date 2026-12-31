#include "../utilities/template.h"

#include "../../content/geometry/lineDistance.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,300000) {
		int lim = it % 2 ? 5 : 1000;
		pt a = randIntPt(lim), b = randIntPt(lim), p = randIntPt(lim);
		if (a == b) {
			assert(isnan(lineDist(a, b, p)));
			continue;
		}
		// Rotate and translate such that a -> b is the positive x-axis
		double h = ((p-a)/((b-a)/abs(b-a))).imag();
		assert(abs(lineDist(a, b, p) - h) < 1e-9);
	}
	cout<<"Tests passed!"<<endl;
}
