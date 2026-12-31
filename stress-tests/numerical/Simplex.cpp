#include "../utilities/template.h"

#include "../../content/numerical/Simplex.h"

double det3(vvd a) { // of the leading n x n matrix, n <= 3
	int n = sz(a);
	if (n == 0) return 1;
	double r = 0;
	rep(c,0,n) { // expand along the first row
		vvd b(a.begin() + 1, a.end());
		for (auto& w : b) w.erase(w.begin() + c);
		r += (c % 2 ? -1 : 1) * a[0][c] * det3(b);
	}
	return r;
}

// Tries all vertices, returns -inf if there are none. As x >= 0, a nonempty region has one.
double best(vvd A, vd b, const vd& c) {
	int n = sz(c);
	rep(i,0,n) A.push_back(vd(n)), A.back()[i] = -1, b.push_back(0);
	double res = -inf;
	rep(mask,0,1<<sz(A)) if (__builtin_popcount(mask) == n) {
		vvd M; vd r, x(n);
		rep(i,0,sz(A)) if (mask >> i & 1) M.push_back(A[i]), r.push_back(b[i]);
		double D = det3(M), val = 0;
		if (D == 0) continue;
		rep(j,0,n) { // Cramer
			vvd M2 = M;
			rep(i,0,n) M2[i][j] = r[i];
			x[j] = det3(M2) / D, val += c[j] * x[j];
		}
		rep(i,0,sz(A)) {
			double s = 0;
			rep(j,0,n) s += A[i][j] * x[j];
			if (s > b[i] + 1e-9) goto bad;
		}
		res = max(res, val);
		bad:;
	}
	return res;
}

int main() {
	{
		vvd A = {{1,-1}, {-1,1}, {-1,-2}};
		vd b = {1,1,-4}, c = {-1,-1}, x;
		T val = LPSolver(A, b, c).solve(x);
		assert(abs(val + 7/3.) < 1e-9); // x = (2/3, 5/3)
	}
	mt19937 rng(1);
	int cnt[3] = {};
	rep(it,0,10000) {
		int n = 1 + rng() % 3, m = 1 + rng() % 5, lim = 1 + rng() % 5;
		auto r = [&]() -> double { return (int)(rng() % (2*lim + 1)) - lim; };
		vvd A(m, vd(n));
		vd b(m), c(n), x;
		for (auto& w : A) for (T& y : w) y = r();
		for (T& y : b) y = r() + (it % 2 ? lim : 0);
		for (T& y : c) y = r();

		double ans = best(A, b, c);
		if (ans > -inf) { // unbounded iff there is a direction in which c^T x increases
			vvd A2 = A; vd b2(m);
			A2.push_back(vd(n, 1)), b2.push_back(1);
			if (best(A2, b2, c) > 1e-9) ans = inf;
		}
		T val = LPSolver(A, b, c).solve(x);
		cnt[ans == inf ? 0 : ans == -inf ? 1 : 2]++;
		if (abs(ans) == inf) assert(val == ans);
		else assert(abs(val - ans) < 1e-7);
		if (ans == -inf) continue;
		assert(sz(x) == n);
		double s = 0;
		rep(j,0,n) assert(x[j] > -1e-7), s += c[j] * x[j];
		if (ans != inf) assert(abs(s - ans) < 1e-7);
		rep(i,0,m) {
			double s = 0;
			rep(j,0,n) s += A[i][j] * x[j];
			assert(s < b[i] + 1e-7);
		}
	}
	assert(min({cnt[0], cnt[1], cnt[2]}) > 300);
	cout<<"Tests passed!"<<endl;
}
