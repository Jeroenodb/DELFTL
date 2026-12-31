#include "../utilities/template.h"

#include "../../content/numerical/BranchAndBound.h"

int main() {
	{ // usage example, with solve() instead of solve(x)
		vvd A = {{1,-1}, {-1,1}, {-1,-2}};
		vd b = {1,1,-4}, c = {-1,-1};
		ILP ilp(A, b, c);
		ilp.solve();
		assert(llround(ilp.ans) == -3); // x = (1, 2), while the LP relaxation has -7/3
	}
	mt19937 rng(1);
	int infeasible = 0, its = 20000;
	rep(it,0,its) {
		int m = 1 + rng() % 4, n = 1 + rng() % 4, lim = 1 + rng() % 10;
		auto r = [&]() -> double { return (int)(rng() % (2*lim + 1)) - lim; };
		vvd A(n, vd(m));
		vd b(n), c(m);
		for (auto& w : A) for (T& y : w) y = r();
		for (T& y : b) y = r() * 2 + (rng() % 2 ? 2 * lim : 0);
		for (T& y : c) y = r();
		ILP ilp(A, b, c);
		// Only bounded problems. Either by lo and hi, or lo = 0 and x_i <= 4 in A
		if (it % 2) rep(i,0,m) ilp.lo[i] = (int)(rng() % 7) - 3, ilp.hi[i] = ilp.lo[i] + rng() % 5;
		else {
			rep(i,0,m) A.push_back(vd(m)), A.back()[i] = 1, b.push_back(4);
			ilp = ILP(A, b, c);
		}
		double ans = -inf;
		vd x(m);
		auto rec = [&](auto self, int i) -> void {
			if (i < m) {
				double hi = min(ilp.hi[i], ilp.lo[i] + 4);
				for (x[i] = ilp.lo[i]; x[i] <= hi; x[i]++) self(self, i+1);
				return;
			}
			rep(k,0,sz(A)) if (inner_product(all(x), A[k].begin(), 0.0) > b[k]) return;
			ans = max(ans, inner_product(all(x), c.begin(), 0.0));
		};
		rec(rec, 0);
		infeasible += ans == -inf;
		ilp.solve();
		assert(ilp.ans == ans);
	}
	assert(infeasible > its / 20 && infeasible < its * 0.95);
	cout<<"Tests passed!"<<endl;
}
