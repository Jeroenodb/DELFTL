#include "../utilities/template.h"

#include "../../content/numerical/IntegrateAdaptive.h"

int main() {
	auto near = [](double a, double b) { return abs(a - b) < 1e-7; };
	rep(a,-5,5) rep(b,a,5) {
		assert(near(quad(a, b, [](double x) { return sin(x); }), cos(a) - cos(b)));
		assert(near(quad(a, b, [](double x) { return exp(x); }), exp(b) - exp(a)));
	}
	assert(near(quad(0, 1, [](double x) { return sqrt(x); }), 2/3.));
	assert(near(quad(-1, 2, [](double x) { return abs(x); }), 2.5));
	assert(near(quad(0, 10, [](double x) { return x < 0.3; }), 0.3)); // discontinuous

	// The usage example, but with a larger eps because it is slow
	double sphereVolume = quad(-1, 1, [](double x) {
		return quad(-1, 1, [&](double y) {
		return quad(-1, 1, [&](double z) {
		return x*x + y*y + z*z < 1; }, 1e-3);}, 1e-3);}, 1e-3);
	assert(abs(sphereVolume - 4 * M_PI / 3) < 1e-2);
	cout<<"Tests passed!"<<endl;
}
