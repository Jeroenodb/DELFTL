#include "../utilities/template.h"

#include "../../content/graph/DFSMatching.h"
#include "../../content/graph/hopcroftKarp.h"

int main() {
	rep(it,0,100000) {
		int n = rand() % 8, m = rand() % 8, e = n && m ? rand() % 20 : 0;
		vector<vi> g(n);
		rep(i,0,e) g[rand() % n].push_back(rand() % m); // with multi-edges
		vi dp(1 << m, -1); // dp[used right nodes] = max matching
		dp[0] = 0;
		rep(i,0,n) for (int b = 1 << m; b--;) if (dp[b] >= 0)
			for (int j : g[i]) if (!(b >> j & 1))
				dp[b | 1 << j] = max(dp[b | 1 << j], dp[b] + 1);
		int best = *max_element(all(dp));
		rep(alg,0,2) {
			vi r(m, -1), used(n);
			assert((alg ? hopcroftKarp(g, r) : dfsMatching(g, r)) == best);
			int size = 0;
			rep(j,0,m) if (r[j] != -1) {
				assert(!used[r[j]]++ && count(all(g[r[j]]), j));
				size++;
			}
			assert(size == best);
		}
	}
	// larger, against each other
	rep(it,0,30) {
		int n = 500, m = 500, e = rand() % 2000;
		vector<vi> g(n);
		rep(i,0,e) g[rand() % n].push_back(rand() % m);
		vi r(m, -1), r2(r);
		assert(dfsMatching(g, r) == hopcroftKarp(g, r2));
	}
	cout<<"Tests passed!"<<endl;
}
