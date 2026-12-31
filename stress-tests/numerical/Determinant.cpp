#include "../utilities/template.h"

#include "../../content/numerical/Determinant.h"

int main() {
	mt19937 rng(1);
	rep(it,0,40000) {
		int n = rng() % 6, lim = rng() % 5 + 1;
		vector<vector<double>> a(n, vector<double>(n));
		for (auto& r : a) for (double& x : r) x = (int)(rng() % (2*lim + 1)) - lim;
		ll ans = 0;
		vi p(n);
		iota(all(p), 0);
		do { // sum over permutations
			ll x = 1;
			rep(i,0,n) x *= (ll)a[i][p[i]];
			rep(i,0,n) rep(j,0,i) if (p[j] > p[i]) x = -x;
			ans += x;
		} while (next_permutation(all(p)));
		assert(abs(det(a) - ans) < 1e-8);
	}
	cout<<"Tests passed!"<<endl;
}
