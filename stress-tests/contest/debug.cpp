#include "../utilities/template.h"

#include "../../content/contest/debug.h"

int main() {
	stringstream ss;
	auto old = cerr.rdbuf(ss.rdbuf());
	map<string, vector<pii>> m = {{"ab", {{1, 2}, {3, 4}}}, {"c", {}}};
	int arr[] = {5, 6};
	#line 1
	DEB(m); DEB(arr); DEB("hi"); DEB(vector<bool>{1, 0}); DEB(1.5);
	cerr.rdbuf(old);
	string want = "L1 m = {(ab, {(1, 2), (3, 4)}), (c, {})}\nL1 arr = {5, 6}\nL1 \"hi\" = hi\n"
		"L1 vector<bool>{1, 0} = {1, 0}\nL1 1.5 = 1.5\n";
	assert(ss.str() == want);
	cout << "Tests passed!" << endl;
}
