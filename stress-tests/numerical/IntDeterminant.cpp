#include "../utilities/template.h"

#include "../../content/numerical/IntDeterminant.h"

ll slowDet(const vector<vector<ll>>& a) { // sum over permutations
	int n = sz(a);
	ll res = 0;
	vi p(n);
	iota(all(p), 0);
	do {
		ll x = 1;
		rep(i,0,n) x = x * (a[i][p[i]] % mod) % mod;
		rep(i,0,n) rep(j,0,i) if (p[j] > p[i]) x = -x;
		res += x;
	} while (next_permutation(all(p)));
	return (res % mod + mod) % mod;
}

int main() {
	mt19937 rng(1);
	rep(it,0,40000) {
		int n = rng() % 6;
		int lim = vi{2, 10, (int)mod, 1000000000}[rng() % 4]; // mod is not prime
		vector<vector<ll>> a(n, vector<ll>(n));
		for (auto& r : a) for (ll& x : r) x = (ll)(rng() % (2*lim + 1u)) - lim;
		if (n > 1 && rng() % 4 == 0) a[0] = a[n-1];
		ll ans = slowDet(a);
		assert(det(a) == ans);
	}
	cout<<"Tests passed!"<<endl;
}
