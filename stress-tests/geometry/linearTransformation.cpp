#include "../utilities/template.h"

#include "../../content/geometry/linearTransformation.h"

int main() {
	srand(1);
	auto rnd = [] { double x = rand()%11-5, y = rand()%11-5; return P(x, y); };
	rep(it,0,100000) {
		P p0 = rnd(), p1 = rnd(), q0 = rnd(), q1 = rnd(), r = rnd();
		if (p0 == p1) continue;
		auto c = [](P p) { return complex<double>(p.x, p.y); };
		// The unique map z -> uz + v with p0 -> q0 and p1 -> q1
		auto u = (c(q1) - c(q0)) / (c(p1) - c(p0)), v = c(q0) - u*c(p0);
		assert(abs(c(linearTransformation(p0, p1, q0, q1, r)) - (u*c(r) + v)) < 1e-9);
	}
	cout<<"Tests passed!"<<endl;
}
