#include "../utilities/template.h"
#include "ntt.h"
#include "../../content/numerical/PowerseriesLog.h"

void test(const vl& a, int n) {
	vl l = polylog(a, n);
	assert(sz(l) == n);
	auto at = [&](int i) { return i < sz(a) ? a[i] : 0; };
	// l' * a = a', coefficient by coefficient
	if (n) assert(l[0] == 0);
	rep(i,1,n) {
		ll s = 0;
		rep(k,1,i+1) s = (s + k * l[k] % mod * at(i - k)) % mod;
		assert(0 <= l[i] && l[i] < mod && s == i * at(i) % mod);
	}
}

int main() {
	assert(polylog({1, 1}, 3) == vl({0, 1, (mod - 1) / 2})); // x - x^2/2
	rep(n,0,40) rep(len,1,40) for (ll hi : {1LL, mod - 1}) {
		vl a = randPoly(len, hi);
		a[0] = 1;
		test(a, n);
	}
	for (int n : {1000, 1024, 1025}) for (int len : {n, 3, 2 * n}) {
		vl a = randPoly(len);
		a[0] = 1;
		test(a, n);
	}
	cout<<"Tests passed!"<<endl;
}
