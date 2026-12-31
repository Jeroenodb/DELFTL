#include "../utilities/template.h"
#include "ntt.h"
#include "../../content/numerical/PowerseriesExp.h"

void test(const vl& a, int n) {
	vl e = polyexp(a, n);
	assert(sz(e) == n);
	// e' = a' * e, coefficient by coefficient
	assert(e[0] == 1);
	rep(i,1,n) {
		ll s = 0;
		rep(k,1,min(i+1, sz(a))) s = (s + k * a[k] % mod * e[i - k]) % mod;
		assert(0 <= e[i] && e[i] < mod && s == i * e[i] % mod);
	}
}

int main() {
	// n = 0 is not tested, polyexp returns {1} then
	// First len >= n, then also len < n: missing coefficients are 0, as in inverse and polylog
	rep(shorter,0,2) {
		rep(n,1,40) rep(len,1,40) if ((len < n) == shorter) for (ll hi : {1LL, mod - 1}) {
			vl a = randPoly(len, hi);
			a[0] = 0;
			test(a, n);
		}
		for (int n : {1000, 1024, 1025}) for (int len : {n, 2 * n, 3}) if ((len < n) == shorter) {
			vl a = randPoly(len);
			a[0] = 0;
			test(a, n);
		}
		cout << (shorter ? "len < n ok" : "len >= n ok") << endl;
	}
	cout<<"Tests passed!"<<endl;
}
