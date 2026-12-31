#include "../utilities/template.h"

#include "../../content/various/BumpAllocatorSTL.h"

int main() {
	int N = 1000;
	vector<vector<int, small<int>>> ed(N);
	vector<vi> ed2(N);
	vector<char, small<char>> cs; // for misalignment
	set<ll, less<ll>, small<ll>> s;
	set<ll> s2;
	rep(it,0,200000) {
		int i = rand() % N, x = rand();
		ed[i].push_back(x), ed2[i].push_back(x);
		if (it % 10 == 0) cs.push_back((char)x), s.insert(x), s2.insert(x);
	}
	rep(i,0,N) {
		assert((size_t)ed[i].data() % alignof(int) == 0);
		assert(equal(all(ed[i]), all(ed2[i])));
	}
	for (auto& x : s) assert((size_t)&x % alignof(ll) == 0);
	assert(equal(all(s), all(s2)));
	cout<<"Tests passed!"<<endl;
}
