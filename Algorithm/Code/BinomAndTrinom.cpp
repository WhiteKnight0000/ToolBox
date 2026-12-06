/**
 * Binom And Trinom
 * Author : WhiteKnight
 * Submit : https://atcoder.jp/contests/abc425/tasks/abc425_e
 */

//O(NK)
vvi64 getBinomVec(int K,i64 mod) {
    vvi64 binom(K, vi64(K, 0));
    binom[0][0] = 1;

    for (int n = 1; n < K; ++n) {
        binom[n][0] = 1;
        for (int k = 1; k <= n; ++k) {
            binom[n][k] = (binom[n - 1][k - 1] + binom[n - 1][k]) % mod;
        }
    }
    return binom;
}

//O(subset)
i64 getTrinom(vvi64& binom,vi64 subsets,i64 mod) {
    i64 trinom = 1;
    i64 accumC = 0;
    for (size_t i = 0; i < subsets.size(); i++)
    {
        accumC += subsets[i];
        trinom *= binom[accumC][subsets[i]];
        trinom %= mod;
    }
    return trinom;
}