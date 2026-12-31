#include "../utilities/template.h"

#include "../../content/strings/KMP.h"

template<class F>
void gen(string& s, int at, int alpha, F f) {
	if (at == sz(s)) f();
	else {
		rep(i,0,alpha) {
			s[at] = (char)('a' + i);
			gen(s, at+1, alpha, f);
		}
	}
}

void test(const string& s) {
	vi p = pi(s);
	rep(i,0,sz(s)) {
		int maxlen = -1;
		rep(len,0,i+1) {
			rep(j,0,len) {
				if (s[j] != s[i+1 - len + j]) goto fail;
			}
			maxlen = len;
fail:;
		}
		assert(maxlen == p[i]);
	}
}

void testMatch() {
	rep(it,0,100000) {
		string s(rand() % 12, 'a'), pat(rand() % 4 + 1, 'a');
		for (char& c : s) c = (char)('a' + rand() % 2);
		for (char& c : pat) c = (char)('a' + rand() % 2);
		vi exp;
		rep(i,0,sz(s)-sz(pat)+1) if (s.substr(i, sz(pat)) == pat) exp.push_back(i);
		assert(match(s, pat) == exp);
	}
}

int main() {
	testMatch();
	// test ~3^11 strings
	rep(n,0,12) {
		string s(n, 'x');
		gen(s, 0, 3, [&]() {
			test(s);
		});
	}
	// then ~4^9 strings
	rep(n,0,10) {
		string s(n, 'x');
		gen(s, 0, 4, [&]() {
			test(s);
		});
	}
	cout<<"Tests passed!"<<endl;
}
