#include "../utilities/template.h"

#include "../../content/data-structures/UnionFind.h"
#include "../../content/data-structures/UnionFindRollback.h"

int main() {
	rep(it,0,5000) {
		int n = rand() % 10 + 1;
		RollbackUF uf(n);
		vi col(n);
		iota(all(col), 0);
		vector<pair<int, vi>> saves = {{uf.time(), col}};
		UF plain(n);
		vi pcol = col;
		auto step = [&](auto& u, vi& c) {
			int a = rand() % n, b = rand() % n, ca = c[a], cb = c[b];
			assert((u.find(a) == u.find(b)) == (ca == cb));
			assert(u.join(a, b) == (ca != cb));
			for (int& x : c) if (x == ca) x = cb;
			rep(i,0,n) {
				assert(u.size(i) == count(all(c), c[i]));
				rep(j,0,n) assert((u.find(i) == u.find(j)) == (c[i] == c[j]));
			}
		};
		rep(op,0,20) {
			step(plain, pcol);
			assert(plain.sameSet(0, n-1) == (pcol[0] == pcol[n-1]));
			if (rand() % 3) step(uf, col);
			else if (rand() % 2) saves.emplace_back(uf.time(), col);
			else {
				saves.resize(rand() % sz(saves) + 1);
				uf.rollback(saves.back().first);
				col = saves.back().second;
				assert(uf.time() == saves.back().first);
				rep(i,0,n) rep(j,0,n) assert((uf.find(i) == uf.find(j)) == (col[i] == col[j]));
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
