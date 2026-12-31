#include "../utilities/template.h"

#include "../../content/various/Sat.h"

int main() {
	int sat = 0, its = 3000;
	rep(it,0,its) {
		int n = rand() % 7 + 1, m = rand() % (5*n), k = rand() % 3 + 1;
		vector<vi> cs(m);
		for (vi& c : cs) rep(i,0,rand() % k + 1) {
			int x = rand() % n;
			// (no clauses with both x and ~x)
			if (!count(all(c), x) && !count(all(c), ~x)) c.push_back(rand() % 2 ? x : ~x);
		}
		auto ok = [&](auto val) {
			for (vi& c : cs) {
				bool any = false;
				for (int x : c) any |= val(max(x, ~x)) == (x >= 0);
				if (!any) return false;
			}
			return true;
		};
		bool exp = false;
		rep(b,0,1 << n) exp |= ok([&](int i) { return b >> i & 1; });
		BCP p(n);
		for (vi& c : cs) p.addClause(c);
		bool got = p.solve();
		if (got != exp) {
			cout << "n = " << n << ", expected " << exp << ", clauses:";
			for (vi& c : cs) { cout << " ("; for (int x : c) cout << x << ' '; cout << ")"; }
			cout << endl;
		}
		assert(got == exp);
		if (got) assert(ok([&](int i) { return p.val[i]; }));
		sat += exp;
	}
	assert(100 < sat && sat < its - 100);
	cout<<"Tests passed!"<<endl;
}
