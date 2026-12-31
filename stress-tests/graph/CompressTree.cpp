#include "../utilities/template.h"

#include "../../content/graph/CompressTree.h"

int main() {
	rep(it,0,50000) {
		int n = rand() % 12 + 1;
		vi par(n), perm(n);
		vector<vi> ed(n);
		iota(all(perm), 0);
		rep(i,1,n) swap(perm[i], perm[1 + rand() % i]);
		rep(i,1,n) {
			int p = perm[rand() % i], v = perm[i];
			par[v] = p, ed[v].push_back(p), ed[p].push_back(v);
		}
		// anc[v]: ancestors of v including itself, going up
		vector<vi> anc(n);
		rep(v,0,n) {
			for (int x = v; x; x = par[x]) anc[v].push_back(x);
			anc[v].push_back(0);
		}
		auto isAnc = [&](int a, int v) { return count(all(anc[v]), a) > 0; };
		auto lcaOf = [&](int a, int b) { return *find_if(all(anc[a]), [&](int x) { return isAnc(x, b); }); };

		LCA lca(ed);
		vi sub;
		rep(i,0,rand() % n + 1) sub.push_back(rand() % n); // may have duplicates
		set<int> exp;
		for (int a : sub) for (int b : sub) exp.insert(lcaOf(a, b));

		vpi res = compressTree(lca, sub);
		set<int> nodes;
		for (auto [p, v] : res) nodes.insert(v);
		assert(nodes == exp && sz(res) == sz(exp));
		assert(res[0].first == 0);
		rep(i,1,sz(res)) {
			// the parent is the closest proper ancestor in the set
			auto [p, v] = res[i];
			int a = par[v];
			while (!exp.count(a)) assert(a), a = par[a];
			assert(0 <= p && p < i && res[p].second == a);
		}
	}
	cout<<"Tests passed!"<<endl;
}
