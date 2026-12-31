#include "../utilities/template.h"

#include "../../content/graph/GeneralMatching.h"

int main() {
	rep(it,0,20000) {
		int n = rand() % 9, m = n > 1 ? rand() % 16 : 0;
		vector<pii> ed;
		vector<vi> adj(n, vi(n));
		rep(i,0,m) { // multi-edges in both directions, but no self loops
			int a = rand() % n, b = rand() % n;
			if (a != b) ed.emplace_back(a, b), adj[a][b] = adj[b][a] = 1;
		}
		vi dp(1 << n);
		rep(b,1,1 << n) {
			int i = __lg(b), r = b ^ 1 << i;
			dp[b] = dp[r];
			rep(j,0,i) if (r >> j & 1 && adj[i][j]) dp[b] = max(dp[b], dp[r ^ 1 << j] + 1);
		}
		auto res = generalMatching(n, ed);
		assert(sz(res) == dp.back());
		vi used(n);
		for (auto [a, b] : res) assert(adj[a][b] && !used[a]++ && !used[b]++);
	}
	cout<<"Tests passed!"<<endl;
}
