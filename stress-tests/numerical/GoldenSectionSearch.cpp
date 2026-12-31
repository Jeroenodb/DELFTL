#include "../utilities/template.h"

#include "../../content/numerical/GoldenSectionSearch.h"

double func(double x) { return 4+x+.3*x*x; }
double m; // position of the minimum
double steep(double x) { return x < m ? 5 * (m - x) : x - m; }
double quadratic(double x) { return (x - m) * (x - m); }
double quartic(double x) { return pow(x - m, 4) + abs(x - m); }

int main() {
	assert(abs(gss(-1000,1000,func) - -1/.6) < 2e-6); // less precise, by rounding of func
	rep(it,0,10000) {
		m = rand() / (double)RAND_MAX * 200 - 100;
		if (it % 10 == 0) m = 100;
		if (it % 10 == 1) m = -100;
		for (auto f : {steep, quadratic, quartic}) assert(abs(gss(-100, 100, f) - m) < 1.1e-7);
	}
	cout<<"Tests passed!"<<endl;
}
