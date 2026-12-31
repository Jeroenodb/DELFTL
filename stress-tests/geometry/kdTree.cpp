#include "../utilities/template.h"

#include "../../content/geometry/kdTree.h"

int main() {
	srand(1);
	rep(it,0,3000) {
		int n = rand()%30 + 1, lim = it % 3 ? rand()%10 + 1 : 1000000000;
		auto rnd = [&] { ll x = rand()%(2*lim) - lim, y = rand()%(2*lim) - lim; return P(x, y); };
		vector<P> ps;
		rep(i,0,n) ps.push_back(rnd());
		KDTree tree(ps);
		rep(it2,0,30) {
			P q = it2 % 5 ? rnd() : ps[rand()%n];
			T best = INF;
			for (P p : ps) best = min(best, (p-q).dist2());
			auto [d, p] = tree.nearest(q);
			assert(d == best && (p-q).dist2() == d && count(all(ps), p));
		}
	}
	cout<<"Tests passed!"<<endl;
}
