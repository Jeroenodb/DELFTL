#include "../utilities/template.h"

// (both headers define inf)
namespace bf {
#include "../../content/graph/BellmanFord.h"
}
namespace fw {
#include "../../content/graph/FloydWarshall.h"
}

const ll INF = 1e18;
int main() {
	int neg = 0;
	rep(it,0,50000) {
		int n = rand() % 7 + 1, m = rand() % 15, lo = rand() % 10 - 5;
		vector<bf::Ed> eds;
		vector<vector<ll>> w(n, vector<ll>(n, fw::inf));
		rep(i,0,m) {
			int a = rand() % n, b = rand() % n, c = rand() % 10 + lo;
			eds.push_back({a, b, c});
			w[a][b] = min<ll>(w[a][b], c);
		}
		// Brute force: shortest walks of at most n edges, nodes on negative
		// closed walks, and then reachability through those.
		vector<vector<ll>> d(n, vector<ll>(n, INF));
		rep(i,0,n) d[i][i] = 0;
		rep(k,0,n) {
			auto e = d;
			for (auto& ed : eds) rep(i,0,n) if (d[i][ed.a] != INF)
				e[i][ed.b] = min(e[i][ed.b], d[i][ed.a] + ed.w);
			d = e;
		}
		auto exp = d;
		rep(k,0,n) if (d[k][k] < 0) rep(i,0,n) rep(j,0,n)
			if (d[i][k] != INF && d[k][j] != INF) exp[i][j] = -INF, neg++;

		fw::floydWarshall(w);
		rep(s,0,n) {
			vector<bf::Node> nodes(n);
			auto es = eds;
			bf::bellmanFord(nodes, es, s);
			rep(t,0,n) {
				ll x = exp[s][t], a = nodes[t].dist, b = w[s][t];
				if (x == INF) assert(a == bf::inf && b == fw::inf);
				else if (x == -INF) assert(a == -bf::inf && b == -fw::inf);
				else assert(a == x && b == x);
			}
			// follow prev from nodes with a finite distance
			rep(t,0,n) if (abs(exp[s][t]) != INF) {
				ll len = 0;
				int at = t, steps = 0;
				while (at != s) {
					int p = nodes[at].prev;
					assert(p != -1 && steps++ < n);
					ll best = INF;
					for (auto& e : eds) if (e.a == p && e.b == at) best = min<ll>(best, e.w);
					len += best, at = p;
				}
				assert(len == exp[s][t]);
			}
		}
	}
	assert(neg > 1000);
	cout<<"Tests passed!"<<endl;
}
