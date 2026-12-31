#include "../utilities/template.h"

// Small N, to be fast and to fit on the stack, and ALPHA = 28 for SuffixTreeExample
#define enum enum { N = 60, ALPHA = 28 }; enum class Unused
#include "../../content/strings/SuffixTree.h"
#undef enum

// The example has to be included in the class itself, a subclass is equivalent.
struct Tree : SuffixTree {
	using SuffixTree::SuffixTree;
#define SuffixTree Tree
#include "../../content/strings/SuffixTreeExample.h"
#undef SuffixTree
};

string randStr(int n, int alpha) {
	string s(n, 'a');
	for (char& c : s) c = (char)('a' + rand() % alpha);
	return s;
}

int main() {
	rep(it,0,30000) {
		int alpha = rand() % 4 + 1;
		string s = randStr(rand() % 21, alpha);
		{ // complete tree: the leaves are exactly the suffixes
			string a = s + '{';
			SuffixTree st(a);
			set<string> leaves, exp;
			auto dfs = [&](auto f, int v, string cur) -> void {
				if (v) cur += a.substr(st.l[v], st.r[v] - st.l[v]);
				int ch = 0;
				rep(c,0,SuffixTree::ALPHA) if (int y = st.t[v][c]; y != -1) {
					ch++;
					assert(st.l[y] < st.r[y] && st.toi(a[st.l[y]]) == c && st.p[y] == v);
					f(f, y, cur);
				}
				if (!ch) assert(leaves.insert(cur).second);
				else assert(!v || ch > 1);
			};
			dfs(dfs, 0, "");
			rep(i,0,sz(a)) exp.insert(a.substr(i));
			assert(leaves == exp);
		}
		SuffixTree st(s); // without dummy: substring matching still works
		rep(q,0,10) {
			string p = randStr(rand() % 5 + 1, alpha);
			int v = 0, i = 0;
			while (i < sz(p)) {
				v = st.t[v][st.toi(p[i])];
				if (v == -1) break;
				int j = st.l[v];
				while (i < sz(p) && j < st.r[v] && p[i] == s[j]) i++, j++;
				if (j < st.r[v]) break;
			}
			assert((i == sz(p)) == (s.find(p) != string::npos));
		}

		string a = randStr(rand() % 10, alpha), b = randStr(rand() % 10, alpha), c = a + '{' + b + '|';
		int best = 0;
		rep(i,0,sz(a)) rep(len,1,sz(a)-i+1)
			if (b.find(a.substr(i, len)) != string::npos) best = max(best, len);
		pii res = Tree::LCS(a, b); // (length, position in a + '{' + b)
		assert(res.first == best);
		if (best) {
			string sub = c.substr(res.second, best);
			assert(a.find(sub) != string::npos && b.find(sub) != string::npos);
		}
	}
	cout<<"Tests passed!"<<endl;
}
