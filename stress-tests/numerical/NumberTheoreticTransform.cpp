#include "../utilities/template.h"
#include "ntt.h"

int main() {
	for (int n : {16, 1, 2, 4, 64, 8, 32, 128}) {
		vl a = randPoly(n), b = a;
		ntt(b);
		ll g = modpow(root, (mod - 1) / n);
		rep(k,0,n) {
			ll sum = 0;
			rep(x,0,n) sum = (sum + a[x] * modpow(g, k * x)) % mod;
			assert(sum == b[k]);
		}
	}
	rep(n,0,40) rep(m,0,40) {
		vl a = randPoly(n), b = randPoly(m);
		assert(conv(a, b) == simpleConv(a, b));
		a = randPoly(n, 1), b = randPoly(m, 1);
		assert(conv(a, b) == simpleConv(a, b));
	}
	vl a = randPoly(3000), b(2500, mod - 1);
	assert(conv(a, b) == simpleConv(a, b));
	cout<<"Tests passed!"<<endl;
}
