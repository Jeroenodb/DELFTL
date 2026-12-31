#include "../utilities/template.h"

#include "../../content/number-theory/Factor.h"

mt19937_64 uni(1);
void assertValid(ull N, vector<ull> prFac){
    ull cur=1;
    for (auto i: prFac){
        if (!isPrime(i)){
            cout<<N<<endl;
            cout<<i<<endl;
            assert(isPrime(i));
        }
        cur *= i;
    }
    if (cur!= N)
        cout<<cur<<' '<<N<<endl;
    assert(cur == N);
}
int main() {
    assert(factor(1).empty());
    assert(factor(2) == vector<ull>{2});
    assert((factor(2299) == vector<ull>{11, 19, 11}));
    rep(n,2,2e4) {
        auto res = factor(n);
        assertValid(n, res);
        res = factor(n*ll(n));
        assertValid(n*ll(n), res);
    }
    rep(i,0,1000) {
        ull n = 1 + (uni()%(3ul<<61));
        auto res = factor(n);
        assertValid(n, res);
    }
    // semiprimes, including one that needs several restarts
    assertValid(352523ull*352817, factor(352523ull*352817));
    rep(i,0,100) {
        ull p = uni()%(1ull<<31), q = uni()%(1ull<<31);
        while (!isPrime(p)) p++;
        while (!isPrime(q)) q++;
        assert(sz(factor(p*q)) == 2);
        assertValid(p*q, factor(p*q));
    }
    cout<<"Tests passed!"<<endl;
}
