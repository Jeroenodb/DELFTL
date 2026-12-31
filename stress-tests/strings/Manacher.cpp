#include "../utilities/template.h"

#include "../../content/strings/Manacher.h"

int main() {
	rep(it,0,200000) {
		int n = rand() % 14, alpha = rand() % 3 + 1;
		string s(n, 'a');
		for (char& c : s) c = (char)('a' + rand() % alpha);
		auto p = manacher(s);
		assert(sz(p[0]) == n+1 && sz(p[1]) == n);
		rep(i,0,n+1) {
			int even = 0, odd = 0;
			while (i-even > 0 && i+even < n && s[i-even-1] == s[i+even]) even++;
			assert(p[0][i] == even);
			if (i == n) break;
			while (i-odd > 0 && i+odd+1 < n && s[i-odd-1] == s[i+odd+1]) odd++;
			assert(p[1][i] == odd);
		}
	}
	cout<<"Tests passed!"<<endl;
}
