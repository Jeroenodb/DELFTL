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
	rep(it,0,300) { // multiset, as in the description
		tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update> t;
		multiset<int> s;
		rep(op,0,200) {
			int x = rand() % 20;
			if (rand() % 3) t.insert(x), s.insert(x);
			else if (s.count(x)) t.erase(t.upper_bound(x)), s.erase(s.find(x));
			assert(t.size() == s.size());
			vi v(all(s));
			rep(i,0,sz(v)) assert(*t.find_by_order(i) == v[i]);
			x = rand() % 22 - 1;
			int lo = lower_bound(all(v), x) - v.begin(), up = upper_bound(all(v), x) - v.begin();
			assert((int)t.order_of_key(x) == lo);
			assert(t.upper_bound(x) == t.find_by_order(lo)); // swapped
			assert(t.lower_bound(x) == t.find_by_order(up));
		}
	}
	cout<<"Tests passed!"<<endl;
}
