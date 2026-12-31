#include "../utilities/template.h"

#include "../../content/data-structures/OrderStatisticTree.h"

int main() {
	example();
	rep(it,0,300) {
		Tree<int> t;
		set<int> s;
		rep(op,0,200) {
			int x = rand() % 40;
			if (rand() % 3) t.insert(x), s.insert(x);
			else t.erase(x), s.erase(x);
			assert(t.size() == s.size());
			vi v(all(s));
			rep(i,0,sz(v)) assert(*t.find_by_order(i) == v[i]);
			assert(t.find_by_order(sz(v)) == t.end());
			x = rand() % 42 - 1;
			assert((int)t.order_of_key(x) == lower_bound(all(v), x) - v.begin());
		}
	}
	cout<<"Tests passed!"<<endl;
}
