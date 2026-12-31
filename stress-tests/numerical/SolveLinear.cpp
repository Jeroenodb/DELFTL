#include "../utilities/template.h"
#include "matrixRank.h"

#include "../../content/numerical/SolveLinear.h"

int main() {
	mt19937 rng(1);
	rep(it,0,100000) {
		int n = rng() % 6, m = rng() % 6, lim = rng() % 3 + 1;
		vector<vector<ll>> a(n, vector<ll>(m)), ab;
		vector<ll> b(n), y(m);
		for (auto& r : a) for (ll& x : r) x = (int)(rng() % (2*lim + 1)) - lim;
		if (n > 2 && rng() % 2) rep(i,0,m) a[0][i] = a[1][i] + a[2][i];
		for (ll& x : y) x = rng() % 5 - 2LL;
		bool solvable = rng() % 2;
		rep(i,0,n) {
			if (solvable) rep(j,0,m) b[i] += a[i][j] * y[j];
			else b[i] = rng() % 5 - 2LL;
		}
		ab = a;
		rep(i,0,n) ab[i].push_back(b[i]);
		int rank = matrixRank(a);

		vector<vd> A(n);
		rep(i,0,n) A[i] = vd(all(a[i]));
		vd B(all(b)), x(m);
		int r = solveLinear(A, B, x);
		assert(r == (matrixRank(ab) == rank ? rank : -1));
		if (r != -1) rep(i,0,n) {
			double s = 0;
			rep(j,0,m) s += a[i][j] * x[j];
			assert(abs(s - b[i]) < 1e-8);
		}
	}
	rep(it,0,3) { // larger, with a known solution
		int n = 200;
		vector<vd> A(n, vd(n));
		vd y(n), b(n), x(n);
		for (double& v : y) v = rng() % 1000;
		rep(i,0,n) rep(j,0,n) A[i][j] = rng() % 1000, b[i] += A[i][j] * y[j];
		assert(solveLinear(A, b, x) == n);
		rep(i,0,n) assert(abs(x[i] - y[i]) < 1e-5);
	}
	cout<<"Tests passed!"<<endl;
}
