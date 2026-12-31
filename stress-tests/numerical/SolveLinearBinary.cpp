#include "../utilities/template.h"

#include "../../content/numerical/SolveLinearBinary.h"

mt19937 rng(1);
void test(int n, int m, int dens, bool solvable) {
	vector<bs> A(n), A2;
	vi b(n), b2;
	bs y, x;
	rep(i,0,m) y[i] = rng() % 2;
	rep(i,0,n) {
		rep(j,0,m) A[i][j] = (int)(rng() % 10) < dens;
		b[i] = solvable ? (A[i] & y).count() % 2 : rng() % 2;
	}
	A2 = A, b2 = b;
	int r = solveLinear(A2, b2, x, m);
	if (solvable) assert(r != -1);
	if (r != -1) rep(i,0,n) assert((int)(A[i] & x).count() % 2 == b[i]);
	rep(j,m,sz(x)) if (r != -1) assert(!x[j]);
	if (m <= 6) { // the number of solutions is 2^(m-rank)
		int sols = 0;
		rep(s,0,1<<m) {
			bool ok = true;
			rep(i,0,n) ok &= (int)(A[i] & bs(s)).count() % 2 == b[i];
			sols += ok;
		}
		assert(sols == (r == -1 ? 0 : 1 << (m - r)));
	}
}

int main() {
	rep(it,0,30000) test(rng() % 7, rng() % 7, 1 + rng() % 9, rng() % 2);
	rep(it,0,5) test(500, 500, 5, true), test(300, 1000, 5, true), test(1000, 300, 5, true);
	cout<<"Tests passed!"<<endl;
}
