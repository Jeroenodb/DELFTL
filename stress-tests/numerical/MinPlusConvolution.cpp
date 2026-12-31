#include "../utilities/template.h"

#pragma GCC target("avx2,bmi")
#include "../../content/numerical/MinPlusConvolution.h"

void test(int n, int m, int lo, int hi) {
	vi a(n), b(m), c(n && m ? n + m - 1 : 0, oo);
	for (int& x : a) x = lo + rand() % (hi - lo + 1);
	for (int& x : b) x = lo + rand() % (hi - lo + 1);
	rep(i,0,n) rep(j,0,m) c[i+j] = min(c[i+j], a[i] + b[j]);
	assert(mpconv(a, b) == c);
}

int main() {
	test(5000, 4000, 0, oo); // big first, to leave garbage in the global arrays
	rep(n,0,50) rep(m,0,50) {
		test(n, m, 0, oo); // answers are capped at oo
		test(n, m, -100000, 100000);
		test(n, m, oo, oo);
		test(n, m, 0, 0);
	}
	rep(it,0,200) test(rand() % 400, rand() % 400, 0, 1000000);
	mpconv(vi(200000, 1), vi(100, 1)); // maximum sizes, for the bounds
	mpconv(vi(100, 1), vi(200000, 1));
	cout<<"Tests passed!"<<endl;
}
