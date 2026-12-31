#include "../utilities/template.h"

// The listing, with a call to this function instead of the comment. Checks that c is
// a centroid and n is right, and counts the paths with K edges.
void handle(vvi& adj, vi& done, int r, int c, int n);
#include "../../build/variants/centroids.h"

int K;
ll paths;
vi comps; // number of components that every vertex was in

void depths(vvi& adj, vi& done, int at, int from, int d, vi& res) {
	res.push_back(d), comps[at]++;
	for (int to : adj[at]) if (to != from && !done[to]) depths(adj, done, to, at, d+1, res);
}
void handle(vvi& adj, vi& done, int r, int c, int n) {
	int total = 1;
	bool foundR = r == c;
	vi cnt(n + 1);
	cnt[0] = 1, comps[c]++;
	for (int to : adj[c]) if (!done[to]) {
		vi ds;
		int before = comps[r];
		depths(adj, done, to, c, 1, ds);
		foundR |= comps[r] > before;
		assert(2 * sz(ds) <= n);
		total += sz(ds);
		for (int d : ds) if (d <= K && K-d <= n) paths += cnt[K-d];
		for (int d : ds) cnt[d]++;
	}
	assert(total == n && foundR && done[c]);
}

int main() {
	rep(it,0,30000) {
		int n = rand() % 25 + 1, w = rand() % 25 + 1; // w = 1 gives a path
		K = rand() % 6 + 1;
		vvi adj(n), dist(n, vi(n, 1000));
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
		paths = 0, comps.assign(n, 0);
		Centroids cd(adj);
		assert(count(all(cd.done), 1) == n);
		assert(paths == want);
		for (int x : comps) assert(x >= 1 && (1 << (x-1)) <= n);
	}
	cout<<"Tests passed!"<<endl;
}
