#include "../utilities/template.h"

#include "../../content/geometry/circumcircle.h"
#include "../utilities/randGeo.h"

int main() {
	srand(1);
	rep(it,0,300000) {
		pt a = randIntPt(10), b = randIntPt(10), c = randIntPt(10);
		if (ccw(a, b, c) == 0) continue; // no circle
		pt o = ccCenter(a, b, c);
		double r = ccRadius(a, b, c);
		for (pt p : {a, b, c}) assert(abs(abs(p-o) - r) < 1e-8);
	}
	cout<<"Tests passed!"<<endl;
}
