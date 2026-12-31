#include "../utilities/template.h"

// make `mod` a variable, to be able to brute force a small one
#define const
#include "../../content/number-theory/ModPow.h"
#undef const
#include "../../content/numerical/BerlekampMassey.h"

template<class F>
void gen(vector<ll>& v, int at, F f) {
	if (at == sz(v)) return f();
	rep(i,0,mod) v[at] = i, gen(v, at+1, f);
}

void test(const vector<ll>& start, const vector<ll>& coef) {
	int n = sz(coef);
	vector<ll> full = start;
	rep(i,n,3*n) {
		full.push_back(0);
		rep(j,0,n) full[i] = (full[i] + coef[j] * full[i-1 - j]) % mod;
	}
	auto res = berlekampMassey(vector<ll>(full.begin(), full.begin() + 2*n));
	assert(sz(res) <= n);
	if (sz(res) == n) assert(res == coef);
	rep(i,sz(res),3*n) { // the 2n terms should also predict the ones after it
		ll x = 0;
		rep(j,0,sz(res)) x = (x + res[j] * full[i-1 - j]) % mod;
		assert(x == full[i]);
	}
}

int main() {
	assert(berlekampMassey({0, 1, 1, 3, 5, 11}) == vector<ll>({1, 2}));
	mod = 5;
	rep(n,1,5) {
		vector<ll> start(n), coef(n);
		gen(start, 0, [&]() { gen(coef, 0, [&]() { test(start, coef); }); });
	}
	mod = 1000000007;
	mt19937 rng(1);
	for (int n : {1, 2, 10, 100, 300}) {
		vector<ll> start(n), coef(n);
		for (ll& x : start) x = rng() % mod;
		for (ll& x : coef) x = rng() % mod;
		test(start, coef);
	}
	cout<<"Tests passed!"<<endl;
}
