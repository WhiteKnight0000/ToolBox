#include <cstdio>
#include <vector>
#include <iostream>
#include <deque>
#include <queue>
#include <tuple>
#include <atcoder/segtree.hpp>
#include <boost/rational.hpp>
#include <atcoder/fenwicktree.hpp>

typedef long long i64;

using namespace std;
using namespace atcoder;
using namespace boost;

template<typename T>
inline void output(const T elem) {
    std::cout << elem << std::endl;
}

template<typename T>
inline void output(const vector<T>& vec) {
    for (T elem : vec) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
}



//Load a index variable on vector. 
class XList {
public:
    //Index starts from 1
    //O(n)
    XList(const vector<i64>& A) {
        i64 N = A.size() - 1;
        A_Fenwick = fenwick_tree<i64>(N + 1);
        xA_fenwick = fenwick_tree<i64>(N + 1);
        sqxA_fenwick = fenwick_tree<i64>(N + 1);
        A_Fenwick.add(0, 0);
        xA_fenwick.add(0, 0);
        sqxA_fenwick.add(0, 0);
        for (i64 i = 1; i < N + 1; i++)
        {
            A_Fenwick.add(i, A[i]);
            xA_fenwick.add(i, i * A[i]);
            sqxA_fenwick.add(i, i * i * A[i]);
        }
    }

    //r(Included),l(Excluded)
    //O(logn)
    i64 iSum(i64 l, i64 r) {
        return xA_fenwick.sum(l, r) - (l - 1) * A_Fenwick.sum(l, r);
    }

    //r(Included),l(Excluded)
    //O(logn)
    i64 sqiSum(i64 l, i64 r) {
        return sqxA_fenwick.sum(l, r) - 2 * (l - 1) * iSum(l, r) - (l - 1) * (l - 1) * A_Fenwick.sum(l, r);
    }
private:
    fenwick_tree<i64> A_Fenwick;
    fenwick_tree<i64> xA_fenwick;
    fenwick_tree<i64> sqxA_fenwick;
};

//Sample ABC423E
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 N, Q;
    cin >> N >> Q;
    vector<i64> A(N + 1);
    for (i64 i = 1; i < N + 1; i++)
    {
        cin >> A[i];
    }
    vector<i64> L(Q + 1);
    vector<i64> R(Q + 1);
    for (i64 i = 1; i < Q + 1; i++)
    {
        cin >> L[i] >> R[i];
    }
    XList AList(A);
    for (i64 i = 1; i < Q + 1; i++)
    {
        i64 D = R[i] - L[i] + 1;
        i64 answer = (D + 1) * AList.iSum(L[i], R[i] + 1) - AList.sqiSum(L[i], R[i] + 1);
        output(answer);
    }
    return 0;
}