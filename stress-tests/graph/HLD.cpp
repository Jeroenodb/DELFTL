#include "../utilities/template.h"

#include "../../content/graph/HLD.h"

// Tests the decomposition through process(), with range add and range sum. The
// leaves are initialized by hand, as LazySegmentTree.h prescribes. HLD-default
// tests the documented behaviour of modifyPath/queryPath without any setup.
template<bool EDGES> void test(int n, int queries) {
	vi par(n, -1), dep(n), perm(n);
	vector<vi> adj(n), ch(n);
	int chain = rand() % 3;
	iota(all(perm), 0);
	rep(i,1,n) swap(perm[i], perm[1 + rand() % i]); // root stays 0
	rep(i,1,n) {
		int p = perm[chain == 0 ? rand() % i : max(0, i - 1 - rand() % (chain*2))];
		int v = perm[i];
		par[v] = p, dep[v] = dep[p] + 1;
		adj[v].push_back(p), adj[p].push_back(v), ch[p].push_back(v);
	}
	rep(i,0,n) rep(j,1,sz(adj[i])) swap(adj[i][j], adj[i][rand() % (j+1)]);

	HLD<EDGES> hld(adj);
	assert(hld.par == par);
	vector<ll> val(n); // for edges: value of the edge to the parent
	auto path = [&](int a, int b) {
		vi r;
		while (a != b) {
			if (dep[a] < dep[b]) swap(a, b);
			r.push_back(a), a = par[a];
		}
		if (!EDGES) r.push_back(a);
		return r;
	};
	rep(it,0,queries) {
		int a = rand() % n, b = rand() % n, x = rand() % 100 - 50, segs = 0;
		if (rand() % 2) {
			hld.process(a, b, [&](int l, int r) { hld.tree.update(l, r, {1, x}); segs++; });
			for (int v : path(a, b)) val[v] += x;
			assert(segs <= 2*__lg(n) + 2);
		}
		ll sum = 0;
		vi p = path(a, b);
		for (int v : p) sum += val[v];
		auto res = hld.queryPath(a, b);
		assert(res.sum == sum && res.len == sz(p));

		vi sub = {a};
		sum = EDGES ? 0 : val[a];
		rep(i,0,sz(sub)) for (int y : ch[sub[i]]) sub.push_back(y), sum += val[y];
		res = hld.querySubtree(a);
		assert(res.sum == sum && res.len == sz(sub) - EDGES);
	}
}

int main() {
	rep(it,0,3000) test<false>(rand() % 12 + 1, 30), test<true>(rand() % 12 + 1, 30);
	rep(it,0,20) test<false>(1000, 100), test<true>(1000, 100);
	cout<<"Tests passed!"<<endl;
}
