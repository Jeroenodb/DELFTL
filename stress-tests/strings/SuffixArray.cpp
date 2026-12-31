#include "../utilities/template.h"

#include "../../content/strings/SuffixArray.h"

string display(const string& s) {
	string ret;
	for(auto &x: s) ret += (char)('a' + x - 1);
	return ret;
}

template<class F>
void gen(string& s, int at, int alpha, F f) {
	if (at == sz(s)) f();
	else {
		rep(i,0,alpha) {
			s[at] = (char)(i + 1);
			gen(s, at+1, alpha, f);
		}
	}
}

void test(const string& s, int alpha) {
	// cout << display(s) << endl;
	string copy = s;
	SuffixArray sa(copy, alpha+1);
	vi suffixes(sz(s)+1), lcp(sz(s)+1);
	iota(all(suffixes), 0);
	sort(all(suffixes), [&](int a, int b) {
		return s.substr(a) < s.substr(b);
	});

	if (suffixes != sa.sa) {
		cout << "sa fails for " << display(s) << ' ' << alpha << endl;
		assert(suffixes == sa.sa);
	}

	rep(i,0,sz(s)) {
		int j = 0;
		while (max(j + suffixes[i], suffixes[i+1]) < sz(s) &&
				s[j + suffixes[i]] == s[j + suffixes[i+1]])
			j++;
		lcp[i+1] = j;
	}

	if (lcp != sa.lcp) {
		cout << "lcp fails for " << display(s) << ' ' << alpha << endl;
		assert(lcp == sa.lcp);
	}
}

int main() {
	const double work = 1e6;
	rep(alpha,1,27) rep(n,0,100) {
		if (n * n * pow(alpha, n) > work) break;
		string s(n, 'x');
		gen(s, 0, alpha, [&]() { test(s, alpha); });
	}
	// default lim, and strings longer than lim
	rep(it,0,20) {
		string s(rand() % 600, 'x');
		int alpha = rand() % 26 + 1;
		for (char& c : s) c = (char)(rand() % alpha + 1);
		test(s, 255);
	}
	cout<<"Tests passed!"<<endl;
}
