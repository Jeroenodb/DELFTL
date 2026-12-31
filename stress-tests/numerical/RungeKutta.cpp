#include "../utilities/template.h"

#include "../../content/numerical/RungeKutta.h"

double growth(double t, double x) { return x * cos(t); } // x = exp(sin(t))
double cubic(double t, double) { return 4*t*t*t - 3*t*t; }
typedef valarray<double> V;
V circle(double, V x) { return {-x[1], x[0]}; }

int main() {
	auto err = [](int n) {
		double x = 1, dt = 2.0 / n;
		rep(i,0,n) x = rk4(i * dt, x, dt, growth);
		return abs(x - exp(sin(2.0)));
	};
	assert(err(1000) < 1e-12);
	assert(12 < err(20) / err(40) && err(20) / err(40) < 20); // global error is O(dt^4)
	rep(i,0,5) assert(abs(rk4(i, 0., 1., cubic) - (pow(i+1, 4) - pow(i, 4) - pow(i+1, 3) + pow(i, 3))) < 1e-9);

	V x = {1, 0};
	rep(i,0,1000) x = rk4(0, x, 0.001, circle);
	assert(abs(x[0] - cos(1)) < 1e-9 && abs(x[1] - sin(1)) < 1e-9);
	cout<<"Tests passed!"<<endl;
}
