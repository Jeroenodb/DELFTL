#include "../utilities/template.h"

#include "../../content/various/BumpAllocatorSTL.h"

// Copy assignment and swap need operator== on the allocator, as the standard requires.
int main() {
	vector<int, small<int>> a = {1, 2, 3}, b;
	b = a;
	assert(b == a && b.data() != a.data());
	b.push_back(4), swap(a, b);
	assert(sz(a) == 4 && sz(b) == 3);
	cout<<"Tests passed!"<<endl;
}
