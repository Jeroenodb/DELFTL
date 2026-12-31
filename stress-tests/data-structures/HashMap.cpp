#include "../utilities/template.h"

#include "../../content/data-structures/HashMap.h"

int main() {
	unordered_map<ll, int> m;
	rep(it,0,500000) {
		// small, negative, and multiples of a large power of two
		ll x = (rand() % 100000 - 50000) * (rand() % 2 ? 1LL : 1LL << 40);
		int op = rand() % 4, v = rand();
		if (op == 0) h[x] = v, m[x] = v;
		else if (op == 1) assert(h.erase(x) == (m.erase(x) > 0));
		else if (op == 2) {
			bool ins = m.insert({x, v}).second;
			assert(h.insert({x, v}).second == ins);
		} else {
			auto a = h.find(x);
			auto b = m.find(x);
			assert((a == h.end()) == (b == m.end()));
			if (b != m.end()) assert(a->second == b->second);
		}
		assert(h.size() == m.size());
	}
	for (auto [k, v] : h) assert(m.at(k) == v);
	cout<<"Tests passed!"<<endl;
}
