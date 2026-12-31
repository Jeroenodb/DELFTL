#pragma once
// NumberTheoreticTransform.h defines `mod`, but so does the ModPow.h it includes.
// So rename the latter, and make it a variable that is set to the right value.
#define const
#define mod modpowMod
#include "../../content/number-theory/ModPow.h"
#undef const
#undef mod
#include "../../content/numerical/NumberTheoreticTransform.h"
int setModpowMod = (modpowMod = mod, 0);

ll ra(ll lo, ll hi) { // random in [lo, hi]
	static mt19937_64 gen(1);
	return uniform_int_distribution<ll>(lo, hi)(gen);
}
vl randPoly(int n, ll hi = mod - 1) {
	vl a(n);
	for (ll& x : a) x = ra(0, hi);
	return a;
}
vl simpleConv(const vl& a, const vl& b) {
	if (a.empty() || b.empty()) return {};
	vl c(sz(a) + sz(b) - 1);
	rep(i,0,sz(a)) rep(j,0,sz(b)) c[i+j] = (c[i+j] + a[i] * b[j]) % mod;
	return c;
}
