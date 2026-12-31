#include "../utilities/template.h"

#include "../../content/graph/LinkCutTree.h"
#include "../../content/data-structures/UnionFind.h"

// The nodes of a splay tree from left to right, without changing it
void inorder(Node* n, bool flip, vector<Node*>& out) {
	if (!n) return;
	inorder(n->c[flip], flip ^ n->flip, out);
	out.push_back(n);
	inorder(n->c[!flip], flip ^ n->flip, out);
}

// Compares with a rooted forest. connected() alone does not notice it if access(v)
// leaves nodes below v on the path, which was a bug in KACTL.
void testPaths() {
	rep(it,0,1500) {
		int N = rand() % 12 + 1;
		LinkCut lc(N);
		vector<set<int>> g(N);
		vi root(N); iota(all(root), 0);
		auto path = [&](int a, int b) { // empty if not connected
			vi par(N, -1), q = {a}, res;
			par[a] = a;
			rep(i,0,sz(q)) for (int y : g[q[i]]) if (par[y] < 0) par[y] = q[i], q.push_back(y);
			if (par[b] < 0) return res;
			for (int x = b; x != a; x = par[x]) res.push_back(x);
			res.push_back(a);
			reverse(all(res));
			return res;
		};
		auto setRoot = [&](int r) { rep(x,0,N) if (!path(r, x).empty()) root[x] = r; };
		auto check = [&](Node* top, vi want) {
			assert(!top->p && !top->pp && !top->flip);
			vector<Node*> have;
			inorder(top, 0, have);
			assert(sz(have) == sz(want));
			rep(i,0,sz(have)) assert(have[i] == &lc.node[want[i]]);
		};
		rep(it2,0,300) {
			int a = rand() % N, b = rand() % N;
			Node *u = &lc.node[a], *v = &lc.node[b];
			vi p = path(a, b);
			switch (rand() % 8) {
			case 0: case 1:
				if (!p.empty()) break;
				lc.link(a, b); // keeps the root of b
				g[a].insert(b), g[b].insert(a);
				setRoot(root[b]);
				break;
			case 2:
				if (g[a].empty()) break;
				b = *next(g[a].begin(), rand() % sz(g[a]));
				lc.cut(a, b); // a and b become the roots
				g[a].erase(b), g[b].erase(a);
				setRoot(a), setRoot(b);
				break;
			case 3:
				lc.makeRoot(u);
				setRoot(a);
				break;
			case 4: // path between two nodes
				if (p.empty()) break;
				lc.makeRoot(u), lc.access(v), v->splay();
				setRoot(a);
				check(v, p);
				break;
			case 5: // path to the root, without changing the root
				lc.access(v), v->splay();
				check(v, path(root[b], b));
				break;
			case 6: // root
				assert(lc.access(v)->first() == &lc.node[root[b]]);
				break;
			case 7: { // lca
				if (p.empty()) break;
				vi x = path(root[a], a), y = path(root[a], b);
				int i = 0;
				while (i < min(sz(x), sz(y)) && x[i] == y[i]) i++;
				lc.access(u);
				assert(lc.access(v) == &lc.node[x[i-1]]);
			}}
		}
	}
}

int main() {
	srand(2);
	testPaths();
	LinkCut lczero(0);
	rep(it,0,2000) {
		int N = rand() % 20 + 1;
		LinkCut lc(N);
		UF uf(N);
		vector<pii> edges;
		rep(it2,0,1000) {
			int v = (rand() >> 4) & 3;
			if (v == 0 && !edges.empty()) { // remove
				int r = (rand() >> 4) % sz(edges);
				pii ed = edges[r];
				swap(edges[r], edges.back());
				edges.pop_back();
				if (rand() & 16)
					lc.cut(ed.first, ed.second);
				else
					lc.cut(ed.second, ed.first);
			} else {
				int a = (rand() >> 4) % N;
				int b = (rand() >> 4) % N;
				uf.e.assign(N, -1);
				for(auto &ed: edges) uf.join(ed.first, ed.second);
				bool c = uf.sameSet(a, b);
				if (!c && v != 1) {
					lc.link(a, b);
					edges.emplace_back(a, b);
				} else {
					assert(lc.connected(a, b) == c);
				}
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
