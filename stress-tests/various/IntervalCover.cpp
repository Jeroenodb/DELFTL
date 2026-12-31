#include "../utilities/template.h"

#include "../../content/various/IntervalCover.h"

int main() {
	rep(it,0,100000) {
		int n = rand() % 7, C = 7;
		pii G(rand() % C, rand() % C);
		if (G.first > G.second) swap(G.first, G.second);
		vector<pii> I(n);
		for (auto& [l, r] : I) {
			l = rand() % C, r = rand() % C;
			if (l > r) swap(l, r);
		}
		auto covers = [&](int b) {
			rep(x,G.first,G.second) {
				bool ok = false;
				rep(i,0,n) ok |= (b >> i & 1) && I[i].first <= x && x < I[i].second;
				if (!ok) return false;
			}
			return true;
		};
		int best = INT_MAX;
		rep(b,0,1 << n) if (covers(b)) best = min(best, __builtin_popcount(b));
		vi R = cover(G, I);
		if (best == INT_MAX || G.first == G.second) assert(R.empty());
		else {
			int b = 0;
			for (int i : R) b |= 1 << i;
			assert(sz(R) == best && covers(b));
		}
	}
	cout<<"Tests passed!"<<endl;
}
