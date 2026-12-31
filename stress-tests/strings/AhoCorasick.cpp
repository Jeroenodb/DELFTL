#include "../utilities/template.h"
#include "../../content/strings/AhoCorasick.h"

#define trav(a, x) for (auto& a : x)

template<class F>
void gen(string& s, int at, int alpha, F f) {
	if (at == sz(s)) f();
	else {
		rep(i,0,alpha) {
			s[at] = (char)('A' + i);
			gen(s, at+1, alpha, f);
		}
	}
}

void test(const string& s) {
	vector<string> pats;
	string cur;
	rep(i,0,sz(s)) {
		if (s[i] == 'A') {
			pats.push_back(cur);
			cur = "";
		}
		else cur += s[i];
	}

	string hay = cur;
	trav(x, pats) if (x.empty()) return;

	AhoCorasick ac(pats);
	vector<vi> positions = ac.findAll(pats, hay);

	// find: longest word ending at each position, and the number of matches
	vi longest = ac.find(hay);
	int state = 0;
	rep(i,0,sz(hay)) {
		int best = 0, num = 0;
		trav(pat, pats) if (sz(pat) <= i+1 && hay.substr(i+1-sz(pat), sz(pat)) == pat)
			best = max(best, sz(pat)), num++;
		assert(longest[i] == -1 ? best == 0 : sz(pats[longest[i]]) == best &&
			hay.substr(i+1-best, best) == pats[longest[i]]);
		state = ac.N[state].next[hay[i] - AhoCorasick::first];
		assert(ac.N[state].nmatches == num);
	}

	vi ord;
	rep(i,0,sz(hay)) {
		ord.clear();
		rep(j,0,sz(pats)) {
			string& pat = pats[j];
			if (hay.substr(i, pat.size()) == pat) {
				ord.push_back(j);
			}
		}
		rep(j,1,sz(positions[i])) // shortest first
			assert(sz(pats[positions[i][j-1]]) <= sz(pats[positions[i][j]]));
		sort(all(positions[i]));

		if (positions[i] != ord) {
			cerr << "failed!" << endl;
			cerr << hay << endl;
			trav(x, pats) cerr << x << endl;
			cerr << "failed at position " << i << endl;
			cerr << "got:" << endl;
			trav(x, positions[i]) cerr << x << ' ';
			cerr << endl;
			cerr << "expected:" << endl;
			trav(x, ord) cerr << x << ' ';
			cerr << endl;
			abort();
		}
	}
}

int main() {
	// test ~4^9 strings
	rep(n,0,10) {
		string s(n, 'x');
		gen(s, 0, 4, [&]() {
			test(s);
		});
	}
	// then ~5^7
	rep(n,0,8) {
		string s(n, 'x');
		gen(s, 0, 5, [&]() {
			test(s);
		});
	}
	cout<<"Tests passed!"<<endl;
}
