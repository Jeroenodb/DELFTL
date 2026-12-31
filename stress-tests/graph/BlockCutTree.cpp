#include "../utilities/template.h"

#include "../../content/graph/BlockCutTree.h" // includes BiconnectedComponents.h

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

int main() {
	rep(it,0,50000) {
		int n = rand() % 9, m = n ? rand() % 14 : 0;
		vector<array<int, 2>> es;
		// Includes multi-edges and self loops. The latter are in no block.
		rep(i,0,m) es.push_back({rand() % n, rand() % n});
		vvi exp = brute(n, es);

		// Bridges are reported as well, as components with one edge.
		ed.assign(n, {});
		rep(i,0,m) {
			auto [a, b] = es[i];
			ed[a].emplace_back(b, i);
			ed[b].emplace_back(a, i);
		}
		vvi got;
		bicomps([&](const vi& edgelist) { got.push_back(edgelist); });
		for (auto& b : got) sort(all(b));
		sort(all(got));
		assert(got == exp);

		blockcut bc(n, es);
		int k = sz(bc.bie);
		got = bc.bie;
		for (auto& b : got) sort(all(b));
		vector<set<int>> verts(k);
		vi cnt(n);
		rep(i,0,k) {
			for (int e : got[i]) for (int v : es[e]) verts[i].insert(v);
			for (int v : verts[i]) cnt[v]++;
		}
		sort(all(got));
		assert(got == exp);

		assert(sz(bc.tree) == n+k && sz(bc.biv) == k && sz(bc.bid) == n);
		vector<vi> tree(n+k), biv(k);
		rep(i,0,k) for (int v : verts[i]) {
			if (cnt[v] > 1) tree[v].push_back(n+i), tree[n+i].push_back(v);
			else biv[i].push_back(v);
		}
		for (auto& v : bc.tree) sort(all(v));
		for (auto& v : bc.biv) sort(all(v));
		assert(bc.tree == tree && bc.biv == biv);
		rep(v,0,n) {
			if (!cnt[v]) assert(bc.bid[v] == -1);
			else assert(verts[bc.bid[v]].count(v));
		}
	}
	cout<<"Tests passed!"<<endl;
}
