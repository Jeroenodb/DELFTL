#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/TopoSort.h"

int main() {
	rep(it,0,20000) {
		int n = rand() % 20;
		int m = n ? rand() % 30 : 0;
		bool acyclic = randBool();
		vi order(n);
		iota(all(order), 0);
		shuffle_vec(order);
		vector<vi> ed(n);
		rep(i,0,m) {
			int a = rand() % n;
			int b = rand() % n;
			if (acyclic && a >= b) continue;
			ed[order[a]].push_back(order[b]);
		}
		vi ret = topoSort(ed);
		if (acyclic) assert(sz(ret) == n);
		// exactly the nodes that are not reachable from a cycle are returned
		vector<vi> reach(n, vi(n));
		rep(i,0,n) for (int j : ed[i]) reach[i][j] = 1;
		rep(k,0,n) rep(i,0,n) rep(j,0,n) reach[i][j] |= reach[i][k] & reach[k][j];
		int good = 0;
		rep(i,0,n) {
			bool bad = reach[i][i];
			rep(j,0,n) bad |= reach[j][j] && reach[j][i];
			good += !bad;
			assert(count(all(ret), i) == !bad);
		}
		assert(sz(ret) == good);
		vi seen(n);
		for (int i : ret) {
			assert(!seen[i]++);
			for (int j : ed[i])
				assert(!seen[j]);
		}
	}
	cout << "Tests passed!" << endl;
	return 0;
}
