#include "../utilities/template.h"

#include "../../content/numerical/Tridiagonal.h"

// Real matrices for which the algorithm is stable. See TridiagonalMod.cpp for
// zeros on the diagonal.
mt19937 rng(1);
double rnd() { return uniform_real_distribution<>(-1, 1)(rng); }

void test(const vector<T>& d, const vector<T>& p, const vector<T>& q) {
	int n = sz(d);
	vector<T> x(n), b(n);
	for (T& v : x) v = rnd();
	rep(i,0,n) {
		b[i] = d[i] * x[i];
		if (i) b[i] += q[i-1] * x[i-1];
		if (i < n-1) b[i] += p[i] * x[i+1];
	}
	vector<T> y = tridiagonal(d, p, q, b);
	assert(sz(y) == n);
	rep(i,0,n) assert(abs(x[i] - y[i]) < 1e-7);
}

int main() {
	rep(it,0,50000) {
		int n = it < 49990 ? 1 + rng() % 10 : 10000;
		vector<T> d(n), p(n-1), q(n-1);
		for (T& x : p) x = rng() % 4 ? rnd() : 0;
		for (T& x : q) x = rng() % 4 ? rnd() : 0;
		rep(i,0,n) { // dominant diagonal, by rows or columns
			d[i] = 0.01 + (it % 2 ? (i < n-1 ? abs(p[i]) : 0) + (i ? abs(q[i-1]) : 0)
				: (i ? abs(p[i-1]) : 0) + (i < n-1 ? abs(q[i]) : 0));
			if (rng() % 2) d[i] *= -1;
		}
		test(d, p, q);

		// L * L^T is positive definite
		vector<T> l(n);
		for (T& x : l) x = 1 + abs(rnd());
		rep(i,0,n) d[i] = l[i] * l[i] + (i ? p[i-1] * p[i-1] : 0);
		rep(i,0,n-1) q[i] = l[i] * p[i];
		test(d, q, q);
	}
	cout<<"Tests passed!"<<endl;
}
