#include "../utilities/template.h"

#include "../../content/numerical/Integrate.h"

int main() {
	auto near = [](double a, double b) { return abs(a - b) < 1e-9 * max(1.0, abs(b)); };
	rep(a,-5,5) rep(b,-5,5) {
		assert(near(quad(a, b, [](double x) { return sin(x); }), cos(a) - cos(b)));
		assert(near(quad(a, b, [](double x) { return exp(x); }), exp(b) - exp(a)));
		// Simpson is exact for cubics
		auto F = [](double x) { return x*x*x*x - x*x*x + 3*x; };
		auto f = [](double x) { return 4*x*x*x - 3*x*x + 3; };
		rep(n,1,5) assert(near(quad(a, b, f, n), F(b) - F(a)));
	}
	// error proportional to h^4
	auto err = [](int n) { return abs(quad(0, 3, [](double x) { return exp(x); }, n) - exp(3) + 1); };
	assert(abs(err(10) / err(20) - 16) < 0.5);
	cout<<"Tests passed!"<<endl;
}
