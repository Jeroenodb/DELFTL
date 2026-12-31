#include "../utilities/template.h"

#include "../../content/numerical/LinearRecurrence.h"

template<class F>
void gen(vector<ll>& v, int at, F f) {
	if (at == sz(v)) return f();
	rep(i,0,mod) v[at] = i, gen(v, at+1, f);
}

void test(const Poly& start, const Poly& coef) {
	int n = sz(coef), size = 5*n + 3;
	Poly full = start;
	rep(i,n,size) {
		full.push_back(0);
		rep(j,0,n) full[i] = (full[i] + coef[j] * full[i-1 - j]) % mod;
	}
	rep(i,0,size) assert(linearRec(start, coef, i) == full[i]);
}

// k'th term by powers of the companion matrix
ll slow(const Poly& start, const Poly& coef, ll k) {
	int n = sz(coef);
	typedef vector<Poly> M;
	auto mul = [&](const M& a, const M& b) {
		M c(n, Poly(n));
		rep(i,0,n) rep(j,0,n) rep(l,0,n) c[i][j] = (c[i][j] + a[i][l] * b[l][j]) % mod;
		return c;
	};
	M a(n, Poly(n)), r = a;
	rep(i,0,n) r[i][i] = 1, a[n-1][i] = coef[n-1-i];
	rep(i,0,n-1) a[i][i+1] = 1;
	for (; k; k /= 2, a = mul(a, a)) if (k & 1) r = mul(r, a);
	ll res = 0;
	rep(i,0,n) res += r[0][i] * start[i];
	return res % mod;
}

int main() {
	rep(n,1,3) {
		Poly start(n), coef(n);
		gen(start,0,[&]() { gen(coef,0,[&]() { test(start, coef); }); });
	}
	mt19937_64 rng(1);
	rep(it,0,300) {
		int n = 1 + rng() % 8;
		Poly start(n), coef(n);
		for (ll& x : start) x = rng() % mod;
		for (ll& x : coef) x = rng() % mod;
		test(start, coef);
		ll k = rng() >> 2;
		assert(linearRec(start, coef, k) == slow(start, coef, k));
	}
	cout<<"Tests passed!"<<endl;
}
