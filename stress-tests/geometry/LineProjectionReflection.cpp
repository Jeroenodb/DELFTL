#include "../utilities/template.h"

#include "../../content/geometry/LineProjectionReflection.h"

typedef Point<double> P;
int main() {
	srand(1);
	auto rnd = [] { double x = rand()%5, y = rand()%5; return P(x, y); };
	rep(it,0,100000) {
		P p = rnd(), a = rnd(), b = rnd();
		if (a == b) continue;
		P proj = lineProj(a, b, p), refl = lineProj(a, b, p, true);
		assert(abs((b-a).cross(proj-a)) < 1e-8); // on the line
		assert(abs((b-a).dot(p-proj)) < 1e-8); // perpendicular
		assert((proj - (refl+p)/2).dist() < 1e-8);
	}
	cout<<"Tests passed!"<<endl;
}
