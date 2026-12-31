#include "../utilities/template.h"

#include "../../content/numerical/HillClimbing.h"

int main() {
	mt19937 rng(1);
	auto r = [&]() { return uniform_real_distribution<>(-1000, 1000)(rng); };
	rep(it,0,20) {
		double x = r(), y = r(), c = r();
		auto res = hillClimb({r(), r()}, [&](P p) { // convex quadratic, with a cross term
			double dx = p[0] - x, dy = p[1] - y;
			return dx*dx + dx*dy + 2*dy*dy + c;
		});
		assert(abs(res.first - c) < 1e-9);
		assert(abs(res.second[0] - x) < 1e-4 && abs(res.second[1] - y) < 1e-4);

		// Fermat point of an equilateral triangle is its center
		auto res2 = hillClimb({r(), r()}, [&](P p) {
			double s = 0;
			rep(i,0,3) s += hypot(p[0] - x - cos(i * 2 * M_PI / 3), p[1] - y - sin(i * 2 * M_PI / 3));
			return s;
		});
		assert(abs(res2.first - 3) < 1e-9);
	}
	cout<<"Tests passed!"<<endl;
}
