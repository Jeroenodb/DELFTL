#include "../utilities/template.h"

#include "../../content/numerical/PolyRoots.h"

int main() {
	auto res = polyRoots({{2,-3,1}},-1e9,1e9);
	assert(sz(res) == 2 && abs(res[0] - 1) < 1e-6 && abs(res[1] - 2) < 1e-6);
	assert(polyRoots({{1,0,1}},-1e9,1e9).empty());

	// Distinct roots, as double roots may or may not be found
	mt19937 rng(1);
	rep(it,0,10000) {
		vi cand(21);
		iota(all(cand), -10);
		shuffle(all(cand), rng);
		int n = rng() % 6, quad = rng() % 3;
		if (n + quad == 0) continue; // constants are not supported
		vector<double> roots;
		Poly p{{rng() % 2 ? 1. : -2.}};
		rep(i,0,n) {
			double r = cand[i] / 4.0;
			roots.push_back(r);
			p.a.push_back(0);
			for (int j = sz(p.a); j--;) p.a[j] = (j ? p.a[j-1] : 0) - r * p.a[j];
		}
		rep(i,0,quad) { // times x^2 + 1
			p.a.resize(sz(p.a) + 2);
			for (int j = sz(p.a); j-- > 2;) p.a[j] += p.a[j-2];
		}
		sort(all(roots));
		auto res = polyRoots(p, -100, 100);
		assert(sz(res) == n);
		rep(i,0,n) assert(abs(res[i] - roots[i]) < 1e-6);
	}
	cout<<"Tests passed!"<<endl;
}
