#include "../utilities/template.h"
#include "../utilities/forest.h"

// Compose ax+b along a path (the order matters), and set a path. See utilities/variants.py
#include "../../build/variants/lctPath.h"

int main() {
	auto rnd = [] { return F{rand() % P, rand() % P}; };
	rep(it,0,4000) {
		int n = rand() % 12 + 1;
		LinkCut t(n);
		Forest g(n);
		vector<F> f(n);
		rep(i,0,n) t.node[i].x = f[i] = rnd(), t.node[i].fix();
		rep(op,0,150) {
			int a = rand() % n, b = rand() % n, c = g.neighbour(a), k = rand() % 6;
			Node *u = &t.node[a], *v = &t.node[b];
			vi p = g.path(a, b);
			if (k == 0 && p.empty()) t.link(a, b), g.link(a, b);
			if (k == 1 && c >= 0 && rand() % 2) t.cut(a, c), g.cut(a, c);
			if (k == 2) v->splay(), v->x = f[b] = rnd(), v->fix();
			if (k == 3) t.makeRoot(u);
			if (k < 4 || p.empty()) continue;
			t.makeRoot(u), t.access(v), v->splay();
			if (k == 4) {
				F x = rnd();
				v->set(x);
				for (int i : p) f[i] = x;
			} else {
				F x, y;
				for (int i : p) x = then(x, f[i]), y = then(f[i], y);
				assert(v->fw == x && v->bw == y && v->len == sz(p));
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
