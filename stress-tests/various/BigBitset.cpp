// The one exception to including template.h first: this header is documented to
// come before everything else.
#include "../../content/various/BigBitset.h"
#include "../utilities/template.h"

template<size_t N> void test() {
	rep(it,0,300) {
		bitset<N> a, b;
		vector<bool> x(N), y(N);
		rep(i,0,(int)N) {
			if (rand() % 3 == 0) a[i] = x[i] = 1;
			if (rand() % 3 == 0) b[i] = y[i] = 1;
		}
		int sh = rand() % (int)(N + 1), cnt = 0;
		auto an = a & b, o = a | b, xo = a ^ b, l = a << sh, r = a >> sh;
		int last = -1, fnd = (int)a._Find_first();
		rep(i,0,(int)N) {
			assert(an[i] == (x[i] && y[i]) && o[i] == (x[i] || y[i]) && xo[i] == (x[i] != y[i]));
			assert(l[i] == (i >= sh && x[i-sh]) && r[i] == (i+sh < (int)N && x[i+sh]));
			if (x[i]) assert(fnd == i), cnt++, last = i, fnd = (int)a._Find_next(i);
		}
		assert(fnd == (int)N && (int)a.count() == cnt && a.any() == (last >= 0));
	}
}

int main() {
	test<1>(), test<63>(), test<64>(), test<65>(), test<200>(), test<1000>();
	cout<<"Tests passed!"<<endl;
}
