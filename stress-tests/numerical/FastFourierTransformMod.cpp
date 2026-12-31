#include "../utilities/template.h"

#include "../../content/numerical/FastFourierTransformMod.h"

mt19937 rng(1);
template<int M> void test(int n, int m, bool big = false) {
	vl a(n), b(m), c(n && m ? n + m - 1 : 0);
	for (ll& x : a) x = big ? M - 1 : rng() % M;
	for (ll& x : b) x = big ? M - 1 : rng() % M;
	rep(i,0,n) rep(j,0,m) c[i+j] = (c[i+j] + a[i] * b[j]) % M;
	assert(convMod<M>(a, b) == c);
}

int main() {
	rep(n,0,40) rep(m,0,40) {
		test<1000000007>(n, m);
		test<1000000007>(n, m, true);
		test<INT_MAX>(n, m);
		test<1000>(n, m);
		test<2>(n, m);
	}
	test<1000000007>(3000, 3000);
	test<1000000007>(3000, 3000, true);
	cout<<"Tests passed!"<<endl;
}
