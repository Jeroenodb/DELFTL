#include "../utilities/template.h"

#include "../../content/graph/BlockCutTree.h"

// Two edges are in the same block iff no vertex separates them.
vvi brute(int n, vector<array<int, 2>>& es) {
	vector<vi> sig(sz(es));
	rep(v,-1,n) { // v = -1 removes nothing
		vi c(n);
		iota(all(c), 0);
		rep(it,0,n) for (auto [a, b] : es) if (a != v && b != v)
			c[a] = c[b] = min(c[a], c[b]);
		rep(i,0,sz(es)) sig[i].push_back(c[es[i][es[i][0] == v]]);
	}
	map<vi, vi> blocks;
	rep(i,0,sz(es)) if (es[i][0] != es[i][1]) blocks[sig[i]].push_back(i);
	vvi ret;
	for (auto& [k, b] : blocks) ret.push_back(b);
	sort(all(ret));
	return ret;
}

int comps(int n, vector<array<int, 2>>& es, int skipV, int skipE) {
	vi c(n);
	iota(all(c), 0);
	rep(it,0,n) rep(i,0,sz(es)) {
		auto [a, b] = es[i];
		if (i != skipE && a != skipV && b != skipV) c[a] = c[b] = min(c[a], c[b]);
	}
	return sz(set<int>(all(c))) - (skipV >= 0);
}

void picture() { // the example in content/graph/BlockCutTree.tex
	vector<array<int, 2>> es = {{0,1},{1,2},{2,3},{0,3},{3,4},{3,5},{5,6},{6,7},{3,7},{5,7},{8,9},{8,9}};
	BlockCut bc(11, es);
	assert(bc.t == vvi({{13},{13},{13},{11,12,13},{11},{12},{12},{12},{14},{14},{},
		{3,4},{3,7,6,5},{0,3,2,1},{8,9}}));
	assert(vvi(bc.e.begin() + 11, bc.e.end()) == vvi({{4},{5,6,7,8,9},{0,1,2,3},{10,11}}));
}

int main() {
	picture();
	rep(it,0,30000) {
		int n = rand() % 9, m = n ? rand() % 14 : 0;
		vector<array<int, 2>> es; // includes multi-edges and self loops
		vvi g(n);
		rep(i,0,m) {
			int a = rand() % n, b = rand() % n;
			es.push_back({a, b});
			g[a].push_back(b), g[b].push_back(a);
		}
		BlockCut bc(n, es);
		vvi& t = bc.t;
		int k = sz(t) - n, C = comps(n, es, -1, -1);
		assert(sz(bc.e) == sz(t));
		rep(v,0,n) assert(bc.e[v].empty());
		vvi blocks(bc.e.begin() + n, bc.e.end());
		vvi tree(n+k);
		rep(i,0,k) {
			set<int> vs;
			for (int e : blocks[i]) for (int v : es[e]) vs.insert(v);
			for (int v : vs) tree[v].push_back(n+i), tree[n+i].push_back(v);
			for (int e : blocks[i])
				assert((sz(blocks[i]) == 1) == (comps(n, es, -1, e) > C)); // bridges
		}
		rep(v,0,n) assert((sz(t[v]) > 1) == (comps(n, es, v, -1) > C)); // cut vertices
		rep(a,0,n) { // on a simple path from a to b iff in a block on the path in the tree
			vvi on(n, vi(n));
			vi path, vis(n);
			auto rec = [&](auto& self, int v) -> void {
				path.push_back(v), vis[v] = 1;
				for (int x : path) on[v][x] = 1;
				for (int u : g[v]) if (!vis[u]) self(self, u);
				path.pop_back(), vis[v] = 0;
			};
			if (it % 10) break;
			rec(rec, a);
			vi par(n+k, -1), q = {a};
			par[a] = a;
			rep(i,0,sz(q)) for (int y : t[q[i]]) if (par[y] < 0) par[y] = q[i], q.push_back(y);
			rep(b,0,n) if (b != a) {
				vi want(n);
				if (par[b] >= 0) for (int x = b; x != a; x = par[x])
					if (x >= n) for (int v : t[x]) want[v] = 1;
				assert(on[b] == want);
			}
		}
		for (auto& v : t) sort(all(v));
		assert(t == tree);
		sort(all(blocks));
		assert(blocks == brute(n, es));
	}
	cout<<"Tests passed!"<<endl;
}
