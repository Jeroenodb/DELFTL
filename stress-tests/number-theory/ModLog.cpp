#include "../utilities/template.h"

#include "../../content/number-theory/ModLog.h"

int main() {
	const int lim = 100;
	rep(m,1,lim) {
		rep(a,0,lim) {
			vector<ll> ans(m, -1);
			ll b = a % m;
			rep(x,1,max(m,2)) {
				if (ans[b] == -1) ans[b] = x;
				b = b * a % m;
			}
			rep(b,0,m) {
				ll res = modLog(a, b, m);
				if (ans[b] != res) {
					cerr << "FAIL" << endl;
					cerr << "Expected log(" << a << ", " << b << ", " << m << ") = " << ans[b] << ", found " << res << endl;
					return 1;
				}
			}
		}
	}
	rep(it,0,100) {
		ll m = rand() % (ll)1e9 + 2, a = rand() % m, b = 1, x = rand() % 1000 + 1;
		rep(i,0,x) b = b * a % m;
		ll res = modLog(a, b, m), c = 1;
		assert(0 < res && res <= x);
		rep(i,0,res) c = c * a % m;
		assert(c == b);
	}
	cout<<"Tests passed!"<<endl;
}
