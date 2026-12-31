#include "../utilities/template.h"

#include "../../content/various/SmallPtr.h" // includes BumpAllocator.h

// The allocator does not align, so only types with the same alignment are mixed.
struct Node { ptr<Node> l, r; int val; Node(int v) : val(v) {} };

ptr<Node> insert(ptr<Node> n, int v) {
	if (!n) return ptr<Node>(new Node(v));
	(v < n->val ? n->l : n->r) = insert(v < n->val ? n->l : n->r, v);
	return n;
}
void walk(ptr<Node> n, vi& out) {
	if (n) walk(n->l, out), out.push_back((*n).val), walk(n->r, out);
}

int main() {
	static_assert(sizeof(ptr<Node>) == 4);
	assert(!ptr<Node>());
	ptr<Node> root;
	vi v(10000), out;
	for (int& x : v) x = rand(), root = insert(root, x);
	walk(root, out);
	sort(all(v));
	assert(v == out);

	// no overlapping allocations, also not after deletes
	vector<ptr<int>> ps;
	rep(i,0,1000) {
		int* p = new int[i+1];
		rep(j,0,i+1) p[j] = i ^ j;
		ps.push_back(p);
		delete new int(i);
	}
	rep(i,0,1000) rep(j,0,i+1) assert(ps[i][j] == (i ^ j));
	cout<<"Tests passed!"<<endl;
}
