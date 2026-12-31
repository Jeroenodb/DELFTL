#include "../utilities/template.h"
#include "../utilities/forest.h"

// Subtree sums, for any root. See utilities/variants.py
#include "../../build/variants/lctSub.h"

int main() {
	rep(it,0,3000) {
		int n = rand() % 12 + 1;
		LinkCut t(n);
		Forest g(n);
		vector<ll> x(n);
		rep(i,0,n) t.node[i].x = x[i] = rand(), t.node[i].fix();
		rep(op,0,150) {
			int a = rand() % n, b = rand() % n, c = g.neighbour(a), k = rand() % 5;
			Node *u = &t.node[a], *v = &t.node[b];
			bool con = !g.path(a, b).empty();
			if (k == 0 && !con) t.link(a, b), g.link(a, b);
			if (k == 1 && c >= 0 && rand() % 2) t.cut(a, c), g.cut(a, c);
			if (k == 2) t.access(v), v->splay(), v->x = x[b] = rand(), v->fix();
			if (k == 3) t.makeRoot(u);
			if (k < 4 || !con) continue;
			t.makeRoot(u), t.access(v), v->splay(); // subtree of b with root a
			ll want = 0;
			rep(y,0,n) {
				vi p = g.path(a, y);
				if (count(all(p), b)) want += x[y];
			}
			assert(v->x + v->virt == want);
		}
	}
	cout<<"Tests passed!"<<endl;
}
