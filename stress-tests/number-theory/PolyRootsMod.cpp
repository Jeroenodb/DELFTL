#include "../utilities/template.h"

// make `mod` a variable, so that small primes can be brute forced as well
#define const
#include "../../content/number-theory/ModPow.h"
#undef const
#include "../../content/number-theory/PolyRootsMod.h"

vi sorted(vi v) { sort(all(v)); return v; }

int main() {
	rng.seed(1);
	vi p = {(int)mod-25,0,1};
	assert(sorted(polyroots(p)) == vi({5, (int)mod-5}));
	assert(polyroots({}).empty() && polyroots({3}).empty());
	assert(polyroots({0, 1}) == vi({0}));

	for (int pr : {3, 5, 7, 13, 101}) {
		mod = pr;
		rep(it,0,2000) {
			vi a(1 + rand() % 7), ans;
			for (int& x : a) x = rand() % pr;
			a.back() = 1 + rand() % (pr - 1);
			rep(x,0,pr) {
				ll v = 0;
				for (int i = sz(a); i--;) v = (v * x + a[i]) % mod;
				if (!v) ans.push_back(x);
			}
			assert(sorted(polyroots(a)) == ans);
		}
	}

	// large mod: planted roots, possibly repeated, times quadratics without roots
	mod = 1e9 + 7;
	rep(it,0,300) {
		set<int> roots;
		vi a = {(int)rnd(1LL, mod-1)};
		rep(i,0,rand() % 8) {
			int r = rand() % 3 ? rnd(0LL, mod-1) : rnd(0, 2);
			roots.insert(r);
			rep(j,0,1 + rand() % 2) a = polymul(a, {int((mod - r) % mod), 1});
		}
		// x^2 + r^2 has no roots, as mod % 4 == 3
		rep(i,0,rand() % 3) {
			ll r = rnd(1LL, mod-1);
			a = polymul(a, {int(r * r % mod), 0, 1});
		}
		assert(sorted(polyroots(a)) == vi(all(roots)));
	}
	cout<<"Tests passed!"<<endl;
}
