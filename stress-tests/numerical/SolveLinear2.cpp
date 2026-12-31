#include "../utilities/template.h"
#include "matrixRank.h"

// SolveLinear2.h is not code by itself, but a list of changes to SolveLinear.h. Apply
// them with macros. Change 1: eliminate from all rows j != i, instead of j >= i+1. That is
// the loop rep(j,i+1,n), the only rep over j which starts at i+1.
#pragma push_macro("rep")
#undef rep
#define rep(v, a, b) rep_##v(a, b)
#define rep_i(a, b) for (int i = a; i < (b); ++i)
#define rep_r(a, b) for (int r = a; r < (b); ++r)
#define rep_c(a, b) for (int c = a; c < (b); ++c)
#define rep_k(a, b) for (int k = a; k < (b); ++k)
#define rep_j(a, b) for (int j = (a) == i+1 ? 0 : (a); j < (b); ++j) if ((a) != i+1 || j != i)
// Change 2: "at the end", which is at the x.assign
#define assign(m, v) assign(m, v); return finish(A, b, x, col, rank)
int finish(vector<vector<double>>&, vector<double>&, vector<double>&, vi&, int);
#include "../../content/numerical/SolveLinear.h"
#undef assign
#pragma pop_macro("rep")

const double undefined = 1e100;
int finish(vector<vd>& A, vd& b, vd& x, vi& col, int rank) {
	int m = sz(x), n = 1, i = -1; // so that the first line of the file runs x.assign once
	#include "../../content/numerical/SolveLinear2.h"
	return rank;
}

int main() {
	mt19937 rng(1);
	int partial = 0;
	rep(it,0,100000) {
		int n = rng() % 6, m = rng() % 6, lim = rng() % 2 + 1;
		vector<vector<ll>> a(n, vector<ll>(m)), ab;
		vector<ll> b(n), y(m);
		for (auto& r : a) for (ll& x : r) x = rng() % 2 ? (int)(rng() % (2*lim + 1)) - lim : 0;
		for (ll& x : y) x = rng() % 5 - 2LL;
		bool solvable = rng() % 4;
		rep(i,0,n) {
			if (solvable) rep(j,0,m) b[i] += a[i][j] * y[j];
			else b[i] = rng() % 5 - 2LL;
		}
		ab = a;
		rep(i,0,n) ab[i].push_back(b[i]);
		int rank = matrixRank(a);

		vector<vd> A(n);
		rep(i,0,n) A[i] = vd(all(a[i]));
		vd B(all(b)), x(m);
		int r = solveLinear(A, B, x), known = 0;
		assert(r == (matrixRank(ab) == rank ? rank : -1));
		if (r == -1 || !solvable) continue;
		rep(j,0,m) { // x[j] is determined iff the unit vector e_j is in the row space
			auto a2 = a;
			a2.push_back(vector<ll>(m));
			a2[n][j] = 1;
			if (matrixRank(a2) == rank) known++, assert(abs(x[j] - y[j]) < 1e-8);
			else assert(x[j] == undefined);
		}
		partial += known && known < m;
	}
	assert(partial > 1000);
	cout<<"Tests passed!"<<endl;
}
