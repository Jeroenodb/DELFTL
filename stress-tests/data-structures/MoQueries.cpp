#include "../utilities/template.h"

int curL = 0, curR = 0, ops = 0;
void add(int ind, int end) {
	if (curL != curR) {
		if (end == 0) assert(ind == curL - 1);
		else assert(ind == curR);
	}
	if (curL == curR) curL = ind, curR = ind + 1;
	else if (ind == curR) curR++;
	else curL--;
	ops++;
}
void del(int ind, int end) {
	if (end == 0) assert(ind == curL);
	else assert(ind == curR - 1);
	if (ind == curR - 1) curR--;
	else curL++;
	assert(curL <= curR);
	ops++;
}

int calc() {
	return curL == curR ? -1 : curL + (curR - curL) * 10;
}

// The header contains the stubs "void add(int ind, int end) { ... }", which are
// not C++. Hide everything before "mo" in the arguments of an ignored attribute.
#pragma GCC diagnostic ignored "-Wattributes"
#define mo )]] vi mo
[[stubs(
#include "../../content/data-structures/MoQueries.h"
#undef mo
#undef K

void test(int n, int q) {
	curL = curR = ops = 0;
	vector<pii> queries(q);
	for (auto& pa : queries) {
		pa.first = rand() % n;
		pa.second = rand() % n;
		if (pa.first > pa.second)
			swap(pa.first, pa.second);
	}
	vi res = mo(queries);
	rep(i,0,q) {
		int l = queries[i].first, r = queries[i].second;
		if (l == r) {
			assert(res[i] == -1);
		} else {
			assert(res[i] == l + (r - l) * 10);
		}
	}
	// blk = 350 is meant for n = q = 1e5
	if (n == q && n == 100'000) assert(ops < n * sqrt(q));
}

namespace MoTree {

vi vals;
int sum;
deque<int> path;
void add(int i, int end) {
	sum += vals[i];
	ops++;
	if (end == 0) path.push_front(i);
	else path.push_back(i);
}
void del(int i, int end) {
	sum -= vals[i];
	ops++;
	assert(!path.empty());
	if (end == 0) {
		assert(path.front() == i);
		path.pop_front();
	} else {
		assert(path.back() == i);
		path.pop_back();
	}
}
int calc() { return sum; }

#include "../../content/data-structures/MoTree.h"

}

void testTr(int n, int q) {
	ops = 0;
	vector<array<int, 2>> queries(q);
	for (auto& pa : queries) {
		pa[0] = rand() % n;
		pa[1] = rand() % n;
	}
	vi par(n), val(n);
	rep(i,1,n) par[i] = rand() % i;
	rep(i,0,n) val[i] = rand() % 1000;
	vector<vi> ed(n);
	rep(i,1,n) ed[par[i]].push_back(i), ed[i].push_back(par[i]);
	MoTree::vals = val;
	MoTree::sum = 0;
	MoTree::path.clear();
	vi res = MoTree::moTree(queries, ed);
	vi seen(n);
	rep(i,0,q) {
		// Tree depth is logarithmic, so compute query answers naively
		int l = queries[i][0], r = queries[i][1];
		int at = l;
		while (at != 0) seen[at] = 1, at = par[at];
		seen[at] = 1;
		int sum = 0;
		while (!seen[r]) sum += val[r], r = par[r];
		at = l;
		while (at != 0) seen[at] = 0, at = par[at];
		seen[at] = 0;
		while (l != r) sum += val[l], l = par[l];
		sum += val[l];
		assert(res[i] == sum);
	}
}

int main() {
	srand(2);
	rep(n,1,15) rep(q,0,n*n) test(n, q), testTr(n, q);
	rep(it,0,30) { // several blocks
		int n = rand() % 3000 + 1, q = rand() % 300;
		test(n, q), testTr(n, q);
	}
	test(100'000, 100'000);
	test(1000, 100'000);
	test(100'000, 100);
	testTr(30'000, 30'000);
	cout << "Tests passed!" << endl;
}
