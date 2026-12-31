#include "../utilities/template.h"

#include "../../content/graph/MaximumClique.h"
namespace maximal {
#include "../../content/graph/MaximalCliques.h"
}

int main() {
    rep(it, 0, 10000) {
        int n =(rand()%32)+1;
        vb ed(n);
        vector<maximal::B> ed2(n);
        int p =rand()%100;
        rep(i, 0, n) rep(j, 0, i) {
            ed[i][j] = (rand() % 100) < p;
            ed[j][i] = ed[i][j];
            ed2[i][j] = ed[i][j];
            ed2[j][i] = ed[j][i];
        }
        int mx = 0;
        maximal::cliques(ed2, [&](auto x){mx = max(mx, int(x.count()));});
        vi res = maxClique(ed);
        assert(mx == sz(res));
        for (int a : res) for (int b : res) assert(a == b || ed[a][b]);
    }
    cout<<"Tests passed!"<<endl;
}

