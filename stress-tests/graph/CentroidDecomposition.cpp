#include "../utilities/template.h"

// Fill in the "handle the paths" line like in a contest: check c, and count the paths with K edges.
int K, level, maxLevel;
ll paths;
#define solve solveOriginal
#include "../../content/graph/CentroidDecomposition.h"
#undef solve

int comp(int v, int p) {
	int s = 1;
	for (int u : adj[v]) if (u != p && !done[u]) s += comp(u, v);
	return s;
}
void depths(int v, int p, int d, vi& res) {
	res.push_back(d);
	for (int u : adj[v]) if (u != p && !done[u]) depths(u, v, d+1, res);
}
void solve(int r, int n) { // same as the listing, with the comment filled in
	assert(comp(r, -1) == n);
	maxLevel = max(maxLevel, ++level);
	int c = -1;
	auto dfs = [&](auto&& self, int at, int from) -> int {
		sz[at] = 1;
		for (int to : adj[at]) if (to != from && !done[to])
			sz[at] += self(self, to, at);
		if (c < 0 && 2*sz[at] >= n) c = at;
		return sz[at];
	};
	dfs(dfs, r, -1), done[c] = 1;
	vi cnt(n + 1);
	cnt[0] = 1;
	for (int to : adj[c]) if (!done[to]) {
		assert(2 * comp(to, -1) <= n);
		vi ds;
		depths(to, c, 1, ds);
		for (int d : ds) if (d <= K && K-d <= n) paths += cnt[K-d];
		for (int d : ds) cnt[d]++;
	}
	for (int to : adj[c]) if (!done[to])
		solve(to, sz[to] < sz[c] ? sz[to] : n - sz[c]);
	level--;
}

int main() {
	rep(it,0,30000) {
		int n = rand() % 25 + 1, w = rand() % 25 + 1; // w = 1 gives a path
		K = rand() % 6 + 1;
		adj.assign(n, {}), sz.assign(n, 0), done.assign(n, 0);
		vvi dist(n, vi(n, 1000));
		vi name(n);
		iota(all(name), 0);
		rep(i,0,n) swap(name[i], name[rand() % (i+1)]);
		rep(i,0,n) dist[i][i] = 0;
		rep(i,1,n) {
			int a = name[i], b = name[max(0, i - 1 - rand() % w)];
			adj[a].push_back(b), adj[b].push_back(a);
			dist[a][b] = dist[b][a] = 1;
		}
		rep(k,0,n) rep(i,0,n) rep(j,0,n) dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
		ll want = 0;
		rep(i,0,n) rep(j,0,i) want += dist[i][j] == K;
		paths = level = maxLevel = 0;
		solve(rand() % n, n);
		assert(paths == want);
		assert((1 << (maxLevel-1)) <= n);
		assert(count(all(done), 1) == n);
		fill(all(done), 0); // and the listing itself
		solveOriginal(rand() % n, n);
		assert(count(all(done), 1) == n);
	}
	cout<<"Tests passed!"<<endl;
}
