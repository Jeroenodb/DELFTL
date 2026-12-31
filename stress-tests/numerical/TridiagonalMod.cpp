#include "../utilities/template.h"

// Tests Tridiagonal.h over the integers mod 5, for all kinds of zeros on the diagonal
const int mod = 5;
struct F {
	int x;
	F(int y = 0) : x((y % mod + mod) % mod) {}
	F operator+(F b) const { return x + b.x; }
	F operator-(F b) const { return x - b.x; }
	F operator*(F b) const { return x * b.x; }
	F operator/(F b) const { assert(b.x); return x * b.x * b.x * b.x; }
	F& operator-=(F b) { return *this = *this - b; }
	F& operator/=(F b) { return *this = *this / b; }
};
double abs(F a) { return a.x != 0; }

#define double F // for "typedef double T"
#include "../../content/numerical/Tridiagonal.h"
#undef double

F det(const vector<F>& d, const vector<F>& p, const vector<F>& q) {
	F a = 1, b = d[0]; // determinants of the leading submatrices
	rep(i,1,sz(d)) a = exchange(b, d[i] * b - p[i-1] * q[i-1] * a);
	return b;
}

int main() {
	mt19937 rng(1);
	int tested = 0;
	rep(it,0,300000) {
		int n = 1 + rng() % 8, zeros = 1 + rng() % 4;
		vector<F> d(n), p(n-1), q(n-1), x(n), b(n);
		for (auto v : {&d, &p, &q, &x}) for (F& y : *v)
			y = (int)(rng() % 5) < zeros ? 0 : rng() % mod;
		if (!det(d, p, q).x) continue; // no unique solution
		rep(i,0,n) {
			b[i] = d[i] * x[i];
			if (i) b[i] = b[i] + q[i-1] * x[i-1];
			if (i < n-1) b[i] = b[i] + p[i] * x[i+1];
		}
		vector<F> y = tridiagonal(d, p, q, b);
		rep(i,0,n) assert(x[i].x == y[i].x);
		tested++;
	}
	assert(tested > 10000);
	cout<<"Tests passed!"<<endl;
}
