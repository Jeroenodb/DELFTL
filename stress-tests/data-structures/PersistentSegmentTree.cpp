#include "../utilities/template.h"

#include "../../content/data-structures/PersistentSegmentTree.h"

int main() {
	rep(it,0,3000) {
		t.assign(1, {});
		// positions around 0, the middle and the end
		vi pos;
		rep(i,0,4) pos.push_back(i), pos.push_back(N/2 - 2 + i), pos.push_back(N - 4 + i);
		vi rt = {0};
		vector<map<int, ll>> have(1);
		rep(op,0,30) {
			int v = rand() % sz(rt), p = pos[rand() % sz(pos)]; // change any version
			ll x = (rand() % 21 - 10) * 1000000000LL;
			rt.push_back(add(rt[v], p, x));
			auto m = have[v];
			m[p] += x;
			have.push_back(m);
		}
		rep(q,0,60) {
			int v = rand() % sz(rt), a = pos[rand() % sz(pos)], b = pos[rand() % sz(pos)] + rand() % 2;
			ll want = 0;
			for (auto [p, x] : have[v]) if (a <= p && p < b) want += x;
			assert(get(rt[v], a, b) == want);
		}
		assert(sz(t) == 1 + 30*21);
	}
	rep(it,0,3000) { // the example in the usage
		t.assign(1, {});
		vi v(rand() % 20);
		for (int& x : v) x = rand() % 10;
		vi rt = {0}; for (int x : v) rt.push_back(add(rt.back(), x, 1));
		int l = rand() % (sz(v)+1), r = rand() % (sz(v)+1), a = rand() % 11, b = rand() % 11;
		if (l > r) swap(l, r);
		int want = 0;
		rep(i,l,r) want += a <= v[i] && v[i] < b;
		assert(get(rt[r], a, b) - get(rt[l], a, b) == want);
	}
	cout<<"Tests passed!"<<endl;
}
