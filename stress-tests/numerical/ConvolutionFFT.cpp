#include "../utilities/template.h"

#include "../../content/numerical/ConvolutionFFT.h"

void test(int n, int m, int lim) {
	vector<ll> a(n), b(m), c(max(0, n + m - 1));
	for (ll& x : a) x = rand() % (2 * lim + 1) - lim;
	for (ll& x : b) x = rand() % (2 * lim + 1) - lim;
	rep(i,0,n) rep(j,0,m) c[i+j] += a[i] * b[j];
	vd r = conv(vd(all(a)), vd(all(b)));
	if (!n || !m) return assert(r.empty());
	assert(sz(r) == sz(c));
	rep(i,0,sz(r)) assert(llround(r[i]) == c[i]);
}

int main() {
	rep(n,0,40) rep(m,0,40) test(n, m, 10), test(n, m, 100000);
	test(3000, 3000, 90000); // just within the bound on sum(a_i^2 + b_i^2) * log N
	cout<<"Tests passed!"<<endl;
}
