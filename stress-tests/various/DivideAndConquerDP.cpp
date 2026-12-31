#include "../utilities/template.h"

vector<vector<ll>> dp;
vector<pii> res;
#include "../../content/various/DivideAndConquerDP.h"

int main() {
	rep(it,0,30000) {
		// f(i, k) = prev[k] + (x[i] - x[k])^2 satisfies the monotonicity requirement
		int n = rand() % 14 + 1, L = rand() % n, R = L + rand() % (n-L+1);
		vector<ll> x(n), prev(n);
		rep(i,0,n) x[i] = rand() % 30, prev[i] = rand() % 100 - 50;
		sort(all(x));
		dp.assign(n, vector<ll>(n));
		rep(i,0,n) rep(k,0,n) dp[i][k] = prev[k] + (x[i]-x[k])*(x[i]-x[k]);
		res.assign(n, {-7, -7});
		DP().solve(L, R);
		rep(i,0,n) {
			if (i < L || i >= R) assert(res[i] == pii(-7, -7));
			else if (i) { // (nothing to choose for i = 0)
				pii best(INT_MAX, 0);
				rep(k,0,i) best = min(best, pii((int)dp[i][k], k));
				assert(res[i] == pii(best.second, best.first));
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
