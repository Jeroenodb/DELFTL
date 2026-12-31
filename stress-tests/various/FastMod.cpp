#include "../utilities/template.h"

#include "../../content/various/FastMod.h"

ull rand_u64() {
	ull ret = rand();
	ret <<= 23;
	ret ^= rand();
	ret <<= 23;
	ret ^= rand();
	return ret;
}

// Correctness
int main() {
	const int bflim = 1000;
	rep(a,0,bflim) rep(b,2,bflim) {
		FastMod bar(b);
		ull ret = bar.reduce(a);
		assert((ret == 0) == (a == 0));
		if (ret >= (ull)b) ret -= b;
		assert(ret == (ull)(a % b));
	}
	rep(it,0,1'000'000) {
		ull a = rand_u64();
		ull b = rand_u64();
		if (b == 0) continue;
		FastMod bar(b);
		ull ret = bar.reduce(a);
		if (ret >= b) ret -= b;
		assert(ret == a % b);
	}
	cout<<"Tests passed!"<<endl;
	return 0;
}
