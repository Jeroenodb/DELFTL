#include "../utilities/template.h"

#include "../../content/geometry/sphericalDistance.h"

int main() {
	srand(1);
	const double PI = acos(-1);
	rep(it,0,300000) {
		// Multiples of 15 degrees, so that equal, antipodal points and poles are common
		int a = rand()%24, b = rand()%13, c = rand()%24, d = rand()%13;
		double f1 = a*PI/12, t1 = b*PI/12, f2 = c*PI/12, t2 = d*PI/12, r = rand()%10 + 1;
		// atan2(|u x v|, u.v) of the unit vectors, with the first at longitude 0
		double f = f2 - f1;
		double dot = sin(t1)*sin(t2)*cos(f) + cos(t1)*cos(t2);
		double crs = hypot(sin(t2)*sin(f), sin(t1)*cos(t2) - cos(t1)*sin(t2)*cos(f));
		double res = sphericalDistance(f1, t1, f2, t2, r);
		// asin loses half the digits for (nearly) antipodal points
		assert(abs(res - r*atan2(crs, dot)) < 1e-6);
	}
	cout<<"Tests passed!"<<endl;
}
