#pragma once

// Slow forest to compare with
struct Forest {
	int n; vector<set<int>> g;
	Forest(int n) : n(n), g(n) {}
	void link(int a, int b) { g[a].insert(b), g[b].insert(a); }
	void cut(int a, int b) { g[a].erase(b), g[b].erase(a); }
	int neighbour(int a) { return g[a].empty() ? -1 : *next(g[a].begin(), rand() % sz(g[a])); }
	vi path(int a, int b) { // empty if not connected
		vi par(n, -1), q = {a}, r;
		par[a] = a;
		rep(i,0,sz(q)) for (int y : g[q[i]]) if (par[y] < 0) par[y] = q[i], q.push_back(y);
		if (par[b] < 0) return r;
		for (int x = b; x != a; x = par[x]) r.push_back(x);
		r.push_back(a);
		reverse(all(r));
		return r;
	}
};
