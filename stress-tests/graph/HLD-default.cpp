#include "../utilities/template.h"

#include "../../content/graph/HLD.h"

// Without further setup, modifyPath sets values and queries return sums:
int main() {
	HLD<false> hld({{1}, {0, 2}, {1}}); // path 0-1-2
	hld.modifyPath(0, 1, 5);
	assert(hld.queryPath(1, 1).sum == 5);
	hld.modifyPath(1, 2, 3);
	assert(hld.queryPath(1, 1).sum == 3);
	assert(hld.queryPath(0, 2).sum == 11);
	assert(hld.querySubtree(1).sum == 6);
	cout<<"Tests passed!"<<endl;
}
