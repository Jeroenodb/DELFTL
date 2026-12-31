#include "../utilities/template.h"

// Other monoids in SegmentTree and LazySegmentTree, see utilities/variants.py
#include "../../build/variants/seg.h"
#include "../../build/variants/affSet.h"
#include "../../build/variants/sumAff.h"
#include "../../build/variants/addMin.h"
#include "../../build/variants/flipRun.h"

int main() {
	auto rnd = [] { return F{rand() % 4 ? rand() % P : rand() % 2, rand() % P}; };
	rep(it,0,6000) {
		int n = rand() % 20 + 1;
		vector<F> f(n); // compose functions, assign (does not commute)
		vector<ll> s(n), m(n); // sum mod P with affine updates, minimum with add
		vi w(n); // longest run of ones with flips
		Tree t(n);
		affSet A(n); sumAff B(n); addMin C(n); flipRun D(n);
		rep(i,0,n) {
			f[i] = rnd(), s[i] = rand() % P, m[i] = rand() % 7, w[i] = rand() % 2;
			t.update(i, f[i]);
			A[i].v = {f[i], 1}, B[i].v = {s[i], 1}, C[i].v = {m[i], 1};
			D[i].v.len = 1, D[i].v.x[w[i]] = {1, 1, 1};
		}
		A.build(), B.build(), C.build(), D.build();
		rep(q,0,60) {
			int l = rand() % (n+1), r = rand() % (n+1);
			if (l > r) swap(l, r);
			if (rand() % 2) {
				F g = rnd(), h = rnd();
				ll x = rand() % 9 - 4;
				A.update(l, r, {1, g}), B.update(l, r, {h}), C.update(l, r, {x}), D.update(l, r, {1});
				rep(i,l,r) {
					t.update(i, g);
					f[i] = g, s[i] = (s[i]*h.a + h.b) % P, m[i] += x, w[i] ^= 1;
				}
			}
			F all;
			ll sum = 0, mn = 1e18, cnt = 0;
			int run = 0, best = 0;
			rep(i,l,r) {
				all = then(all, f[i]), sum = (sum + s[i]) % P;
				if (m[i] < mn) mn = m[i], cnt = 0;
				cnt += m[i] == mn;
				run = w[i] ? run + 1 : 0, best = max(best, run);
			}
			assert(t.query(l, r) == all && A.get(l, r).f == all);
			assert(B.get(l, r).s == sum);
			if (l < r) assert(C.get(l, r).mn == mn && C.get(l, r).cnt == cnt);
			assert(D.get(l, r).x[1].b == best);
		}
	}
	cout<<"Tests passed!"<<endl;
}
