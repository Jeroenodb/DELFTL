#include "../utilities/template.h"

#include "../../content/various/SIMD.h"

int main() {
	if (!__builtin_cpu_supports("avx2")) { cout<<"Skipped, no AVX2"<<endl; return 0; }
	assert(all_zero(zero()) && !all_zero(one()) && all_one(one()) && !all_one(zero()));
	rep(it,0,20000) {
		int v[8], sum = 0;
		for (int& x : v) x = rand() % 2001 - 1000, sum += x;
		mi m = L(v);
		assert(sumi32(m) == sum);
		mi bit = _mm256_xor_si256(m, m);
		((int*)v)[0] = 0; // keep v alive
		int w[8] = {}; w[rand() % 8] = 1 << rand() % 31;
		mi one1 = L(w);
		assert(all_zero(bit) && !all_zero(one1) && !all_one(_mm256_andnot_si256(one1, one())));

		int n = rand() % 70;
		vector<short> a(n+1), b(n+1);
		// Non-negative only: the example zero-extends the 32-bit products.
		ll exp = 0;
		rep(i,0,n) {
			a[i] = (short)(rand() % 32768), b[i] = (short)(rand() % 32768);
			if (a[i] < b[i]) exp += a[i] * b[i];
		}
		assert(example_filteredDotProduct(n, a.data(), b.data()) == exp);
	}
	cout<<"Tests passed!"<<endl;
}
