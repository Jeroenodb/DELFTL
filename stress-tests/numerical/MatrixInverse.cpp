#include "../utilities/template.h"
#include "matrixRank.h"

#include "../../content/numerical/MatrixInverse.h"

int main() {
	mt19937 rng(1);
	rep(it,0,30000) {
		int n = it < 29995 ? rng() % 7 : 80, lim = rng() % 5 + 1;
		vector<vector<ll>> a(n, vector<ll>(n));
		for (auto& r : a) for (ll& x : r) x = (int)(rng() % (2*lim + 1)) - lim;
		if (n > 2 && rng() % 4 == 0) a[0] = a[n-1];
		if (n > 2 && rng() % 4 == 0) rep(i,0,n) a[i][1] = 2*a[i][0] - a[i][2];
		vector<vector<double>> b(n);
		rep(i,0,n) b[i] = vector<double>(all(a[i]));
		int r = matInv(b);
		assert(r == matrixRank(a));
		if (r == n) rep(i,0,n) rep(j,0,n) {
			double x = 0;
			rep(k,0,n) x += a[i][k] * b[k][j];
			assert(abs(x - (i == j)) < 1e-7);
		}
	}
	cout<<"Tests passed!"<<endl;
}
