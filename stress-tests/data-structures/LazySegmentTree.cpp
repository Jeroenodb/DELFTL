#include "../utilities/template.h"

#include "../../content/data-structures/LazySegmentTree.h"

int main() {
	rep(it,0,20000) {
		int n = rand() % 18;
		segtree seg(n);
		vector<ll> v(n);
		rep(i,0,n) v[i] = rand() % 21 - 10, seg[i].v = {v[i], 1};
		if (rand() % 8) seg.build();
		else { // also usable without build, setting values by updates
			rep(i,0,n) seg[i].v = {0, 1};
			seg.build();
			rep(i,0,n) seg.update(i, i+1, {0, v[i]});
		}
		rep(op,0,30) {
			int l = rand() % (n+1), r = rand() % (n+1);
			if (l > r) swap(l, r);
			if (rand() % 2) {
				ll a = rand() % 4 - 1, b = rand() % 21 - 10; // a=0: set, a=1: add
				seg.update(l, r, {a, b});
				rep(i,l,r) v[i] = v[i]*a + b;
			}
			auto [sum, len] = seg.get(l, r);
			assert(sum == accumulate(v.begin() + l, v.begin() + r, 0LL));
			assert(len == r - l);
		}
	}
	cout<<"Tests passed!"<<endl;
}
