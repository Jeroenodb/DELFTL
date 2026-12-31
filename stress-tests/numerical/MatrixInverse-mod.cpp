#include "../utilities/template.h"
#include "matrixRank.h"

// make `mod` a variable, as small primes give more interesting matrices
#define const
#include "../../content/number-theory/ModPow.h"
#undef const
#include "../../content/numerical/MatrixInverse-mod.h"

int main() {
	mt19937 rng(1);
	for (int p : {2, 3, 5, 1000000007}) {
		mod = p;
		rep(it,0,10000) {
			int n = it < 9995 ? rng() % 7 : 80;
			vector<vector<ll>> a(n, vector<ll>(n)), b;
			for (auto& r : a) for (ll& x : r) x = rng() % 3 ? rng() % mod : 0;
			b = a;
			int r = matInv(b);
			assert(r == matrixRank(a, mod));
			if (r == n) rep(i,0,n) rep(j,0,n) {
				ll x = 0;
				rep(k,0,n) x = (x + a[i][k] * b[k][j]) % mod;
				assert(x == (i == j) && 0 <= b[i][j] && b[i][j] < mod);
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
