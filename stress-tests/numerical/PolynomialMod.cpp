#include "../utilities/template.h"
#include "ntt.h"
#include "../../content/numerical/PolynomialMod.h"

void test(const vl& a, const vl& b) {
	int n = sz(a), m = sz(b);
	vl d = polydiv(a, b), r = polymod(a, b);
	assert(sz(d) == max(0, n - m + 1) && sz(r) == m - 1);
	// a = b*d + r with deg(r) < deg(b) determines d and r
	vl c = simpleConv(b, d);
	c.resize(max(n, m - 1));
	rep(i,0,sz(r)) assert(0 <= r[i] && r[i] < mod), c[i] = (c[i] + r[i]) % mod;
	rep(i,0,sz(c)) assert(c[i] == (i < n ? a[i] : 0));
}

int main() {
	assert(polydiv({1, 2, 1}, {1, 1}) == vl({1, 1}));
	assert(polymod({3, 2, 1}, {1, 1}) == vl({2}));
	rep(n,0,35) rep(m,1,35) for (ll hi : {1LL, 2LL, mod - 1}) {
		vl a = randPoly(n, hi), b = randPoly(m, hi); // a may have leading zeros
		b.back() = ra(1, hi);
		test(a, b);
		test(simpleConv(a, b), b);
		assert(polymod(simpleConv(a, b), b) == vl(m - 1));
		fill(all(a), 0);
		test(a, b);
	}
	for (auto [n, m] : vector<pii>{{3000, 1000}, {2048, 1024}, {2047, 1024}, {2000, 2}, {1000, 1}, {1000, 1000}, {500, 1000}})
		test(randPoly(n), [&] { vl b = randPoly(m); b.back() = mod - 1; return b; }());
	cout<<"Tests passed!"<<endl;
}
