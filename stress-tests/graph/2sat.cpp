#include "../utilities/template.h"

#include "../../content/graph/2sat.h"

int main1() {
	const int N = 100000, M = 500000;
	// Random constraints, unsolvable
	{
		TwoSat ts(N);
		rep(i,0,M) {
			int r = rand();
			int s = r;
			r >>= 2;
			int a = r % N;
			r >>= 5;
			int b = r % N;
			if (a == b) continue;
			ts.either(a ^ (s&1 ? 0 : -1), b ^ (s&2 ? 0 : -1));
		}
		assert(ts.solve() == 0);
	}
	// Random solvable instance
	{
		vector<bool> v(N);
		rep(i,0,N) v[i] = rand() & (1 << 20);
		TwoSat ts(N);
		rep(i,0,M) {
			int r = rand();
			int s = r;
			r >>= 2;
			int a = r % N;
			r >>= 5;
			int b = r % N;
			if (a == b) continue;
			ts.either(a ^ (v[a] ? 0 : -1), b ^ (s&1 ? 0 : -1));
		}
		assert(ts.solve() == 1);
	}
	return 0;
}

int main2() {
	int N = 4;
	TwoSat ts(N);
	ts.either(0,1);
	ts.either(0,~1);
	ts.either(~2,~3);
	assert(ts.solve()==1);
	assert(ts.values == vi({1, 1, 0, 0}));
	return 0;
}

int ra() {
	static unsigned X;
	X *= 1283611;
	X += 123;
	return X >> 1;
}

// Small instances against brute force, both satisfiable and not
void testBrute() {
	int sat = 0;
	rep(it,0,50000) {
		int n = ra() % 5, m = n ? ra() % 10 : 0;
		TwoSat ts(n);
		vector<function<bool(int)>> cons;
		auto lit = [&]() { int x = ra() / 16 % n; return ra() & 64 ? x : ~x; };
		auto ev = [](int mask, int x) { return (mask >> max(x, ~x) & 1) == (x >= 0); };
		rep(i,0,m) {
			int type = ra() / 32 % 6;
			if (type == 0) {
				int x = lit();
				ts.setValue(x);
				cons.push_back([=](int b) { return ev(b, x); });
			} else if (type == 1) {
				vi li;
				rep(j,0,n) if (ra() & 64) li.push_back(ra() & 64 ? j : ~j);
				ts.atMostOne(li);
				cons.push_back([=](int b) { int c = 0; for (int x : li) c += ev(b, x); return c <= 1; });
			} else {
				int x = lit(), y = lit();
				ts.either(x, y);
				cons.push_back([=](int b) { return ev(b, x) || ev(b, y); });
			}
		}
		auto ok = [&](int b) { for (auto& f : cons) if (!f(b)) return false; return true; };
		bool any = false;
		rep(b,0,1 << n) any |= ok(b);
		assert(ts.solve() == any);
		sat += any;
		if (any) {
			int b = 0;
			rep(i,0,n) b |= ts.values[i] << i;
			assert(ok(b));
		}
	}
	assert(1000 < sat && sat < 49000);
}

// Test at_most_one
int main() {
	main1();
	main2();
	testBrute();
	const int N = 100, M = 400;
	rep(it,0,100) {
		vector<bool> v(N);
		rep(i,0,N) v[i] = ra() & (1 << 20);
		TwoSat ts(N);
		vector<vi> atm;
		vi r;
		rep(i,0,M) {
			if (ra()%100 < 5) {
				int r = ra();
				int s = r;
				r >>= 2;
				int a = r % N;
				r >>= 5;
				int b = r % N;
				if (a == b) continue;
				ts.either(v[a] ? a : ~a, (s&1) ? b : ~b);
			} else {
				int k = ra() % 4 + 1;
				r.clear();
				rep(ki,0,k-1) {
					int a = ra() % N;
					r.push_back(v[a] ? ~a : a);
				}
				r.push_back(ra() % (2*N) - N);
				random_shuffle(all(r), [](int x) { return ra() % x; });
				ts.atMostOne(r);
				atm.push_back(r);
			}
		}
		assert(ts.solve());
		for(auto &r: atm) {
			int co = 0;
			for(auto &x: r) co += (ts.values[max(x, ~x)] == (x >= 0));
			assert(co <= 1);
		}
	}
	cout<<"Tests passed!"<<endl;
	return 0;
}
