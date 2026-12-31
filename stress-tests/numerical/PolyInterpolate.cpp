#include "../utilities/template.h"

#include "../../content/numerical/PolyInterpolate.h"

int main() {
	mt19937 rng(1);
	rep(it,0,20000) {
		int n = 1 + rng() % 8;
		vd p(n), x(n), y(n);
		for (double& c : p) c = (int)(rng() % 21) - 10;
		bool cheb = n > 1 && rng() % 2;
		vi ints(21);
		iota(all(ints), -10);
		shuffle(all(ints), rng);
		rep(i,0,n) {
			x[i] = cheb ? 3 * cos(i / (n - 1.0) * M_PI) : ints[i] / 3.0;
			for (int j = n; j--;) y[i] = y[i] * x[i] + p[j];
		}
		vd q = interpolate(x, y, n);
		assert(sz(q) == n);
		rep(i,0,n) assert(abs(p[i] - q[i]) < 1e-5);
	}
	cout<<"Tests passed!"<<endl;
}
