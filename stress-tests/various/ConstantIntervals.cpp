#include "../utilities/template.h"

#include "../../content/various/ConstantIntervals.h"

int main() {
	rep(it,0,100000) {
		int n = rand() % 15, from = rand() % 10 - 5, k = rand() % 6 + 1;
		vi v(n);
		for (int& x : v) x = rand() % k;
		sort(all(v));
		if (rand() % 2) reverse(all(v));
		vector<array<int, 3>> exp, got;
		rep(i,0,n) {
			if (!i || v[i] != v[i-1]) exp.push_back({from+i, 0, v[i]});
			exp.back()[1] = from+i+1;
		}
		constantIntervals(from, from+n, [&](int x) { assert(from <= x && x < from+n); return v[x-from]; },
			[&](int lo, int hi, int val) { got.push_back({lo, hi, val}); });
		assert(got == exp);
	}
	cout<<"Tests passed!"<<endl;
}
