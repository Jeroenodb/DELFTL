#include "../utilities/template.h"

#include "../../content/numerical/Polynomial.h"

int main() {
	mt19937 rng(1);
	auto r = [&]() -> double { return (int)(rng() % 11) - 5; };
	assert(Poly{{}}(3) == 0);
	rep(it,0,20000) { // all with small integers, so everything is exact
		int n = 1 + rng() % 8;
		Poly p;
		rep(i,0,n) p.a.push_back(r());
		double x = r(), x0 = r(), val = 0, der = 0;
		rep(i,0,n) val += p.a[i] * pow(x, i);
		rep(i,1,n) der += i * p.a[i] * pow(x, i-1);
		assert(p(x) == val);

		Poly d = p, q = p;
		d.diff();
		assert(sz(d.a) == n-1 && d(x) == der);

		// q = p * (x - x0)
		q.a.insert(q.a.begin(), 0);
		rep(i,0,n) q.a[i] -= x0 * p.a[i];
		assert(q(x) == val * (x - x0));
		q.divroot(x0);
		assert(q.a == p.a);
	}
	cout<<"Tests passed!"<<endl;
}
