# Binom And Trinom 仕様書兼説明書

## 1. 概要

本ライブラリは、パスカルの三角形を用いて任意の法（Modulus）の下で**二項係数（Binomial Coefficient）**テーブルを前計算し、それを利用して**多項係数（Multinomial Coefficient）**を高速に計算するC++実装です。

- **Verify**:
  - [AtCoder Beginner Contest 425 E](https://atcoder.jp/contests/abc425/tasks/abc425_e)

乗法逆元を用いず加算のみでテーブルを構築するため、法 `mod` が**素数でない（合成数の）場合でも正しく動作する**のが特徴です。二項係数テーブルを生成する `getBinomVec` と、多項係数を計算する `getTrinom` の2つの関数を提供します。

---

## 2. 前提条件・依存関係

本コードを使用するには、以下の標準ライブラリおよび独自の型が事前に定義されている必要があります。

- **標準ライブラリ**: `<vector>`, `<cstddef>`
- **独自定義型**:
  - `i64`: 64ビット符号付き整数型（例: `using i64 = long long;`）
  - `vi64`: `i64` の1次元動的配列（例: `using vi64 = std::vector<i64>;`）
  - `vvi64`: `i64` の2次元動的配列（例: `using vvi64 = std::vector<vi64>;`）

---

## 3. アルゴリズムと数式定義

### 3.1 二項係数テーブル（`getBinomVec`）

$0 \le k \le n < K$ を満たす整数 $n, k$ に対し、二項係数 $\binom{n}{k} \bmod M$ をパスカルの三角形の漸化式を用いて動的計画法で計算します。

$$\binom{n}{0} = 1 \quad (0 \le n < K)$$

$$\binom{n}{k} = \left( \binom{n-1}{k-1} + \binom{n-1}{k} \right) \bmod M \quad (1 \le k \le n < K)$$

### 3.2 多項係数（`getTrinom`）

非負整数列 $C = (c_0, c_1, \dots, c_{m-1})$ とその総和 $S = \sum_{i=0}^{m-1} c_i$ に対する多項係数 $\binom{S}{c_0, c_1, \dots, c_{m-1}} \bmod M$ を計算します。累積和 $A_i = \sum_{j=0}^{i} c_j$ を用いることで、多項係数は以下のように二項係数の積として分解できます。

$$\binom{S}{c_0, c_1, \dots, c_{m-1}} = \frac{S!}{c_0! \, c_1! \cdots c_{m-1}!} = \prod_{i=0}^{m-1} \binom{A_i}{c_i} \pmod M$$

---

## 4. 関数仕様

### 4.1 `getBinomVec`

パスカルの三角形を用いて二項係数の2次元テーブルを生成する関数です。

```cpp
vvi64 getBinomVec(int K, i64 mod)
```

#### 引数
| 引数名 | 型 | 説明 |
| :--- | :--- | :--- |
| `K` | `int` | テーブルのサイズ。$0 \le n < K$ の範囲の二項係数を計算します。 |
| `mod` | `i64` | 計算の法となる正の整数（素数である必要はありません）。 |

#### 戻り値
- `vvi64`: サイズ $K \times K$ の2次元配列 `binom`。$0 \le k \le n < K$ に対して `binom[n][k]` に $\binom{n}{k} \bmod \text{mod}$ が格納されます（$k > n$ の領域は $0$）。

---

### 4.2 `getTrinom`

前計算された二項係数テーブルを用いて、指定された各グループの要素数から多項係数を計算する関数です。

```cpp
i64 getTrinom(vvi64& binom, vi64 subsets, i64 mod)
```

#### 引数
| 引数名 | 型 | 説明 |
| :--- | :--- | :--- |
| `binom` | `vvi64&` | `getBinomVec` で事前に計算した二項係数テーブルへの参照。 |
| `subsets` | `vi64` | 各グループの要素数 $c_0, c_1, \dots, c_{m-1}$ を格納した非負整数列。 |
| `mod` | `i64` | 計算の法となる正の整数（`binom` 生成時と同じ値を指定）。 |

#### 戻り値
- `i64`: 多項係数 $\binom{\sum c_i}{c_0, c_1, \dots, c_{m-1}} \bmod \text{mod}$ の計算結果。

---

## 5. 計算量

テーブルのサイズを $K$、配列 `subsets` の長さを $M$ とします。

| 関数 | 時間計算量 | 空間計算量 | 備考 |
| :--- | :--- | :--- | :--- |
| `getBinomVec(K, mod)` | $O(K^2)$ | $O(K^2)$ | 2次元配列の構築 |
| `getTrinom(binom, subsets, mod)` | $O(M)$ | $O(M)$ | 引数 `subsets` の値渡しによるコピーを含む（作業領域自体は $O(1)$） |

---

## 6. 使用例

```cpp
#include <iostream>
#include <vector>

using i64 = long long;
using vi64 = std::vector<i64>;
using vvi64 = std::vector<vi64>;

int main() {
    const int MAX_N = 5000;
    const i64 MOD = 1000000000; // 合成数でも動作する

    // 0 <= n <= MAX_N の二項係数テーブルを前計算（サイズは MAX_N + 1）
    vvi64 binom = getBinomVec(MAX_N + 1, MOD);

    // 同じものを含む順列の総数を計算（例: Aが2個, Bが1個, Cが1個 -> 4! / (2!1!1!) = 12）
    vi64 subsets = {2, 1, 1};
    i64 ans = getTrinom(binom, subsets, MOD);

    std::cout << "Multinomial Coefficient: " << ans << std::endl; // 12

    return 0;
}
```

---

## 7. 注意事項・制約

1. **テーブルサイズ `K` の指定について**
   - `getBinomVec(K, mod)` が計算する範囲は $0 \le n \le K - 1$ です。`getTrinom` に渡す `subsets` の要素の総和を $S$ としたとき、配列外参照を防ぐために必ず **$K \ge S + 1$** を満たすようにテーブルを生成してください。
2. **乗算時のオーバーフローについて**
   - `getTrinom` 内部で `trinom *= binom[accumC][subsets[i]];` の計算を行うため、$(\text{mod} - 1)^2$ が64ビット符号付き整数（`i64`）の最大値（約 $9.22 \times 10^{18}$）を超えないようにしてください（目安として $\text{mod} \le 3 \times 10^9$）。
3. **$\text{mod} = 1$ の場合の挙動**
   - `getBinomVec` 内の基底ケース `binom[n][0] = 1` には剰余演算が適用されていません。$\text{mod} = 1$ を指定した場合、テーブルの $k = 0$ 列に `1` が格納されます（`getTrinom` は `subsets` が空でない限りループ内で `% mod` を行うため `0` を返しますが、`subsets` が空の場合は `1` が返ります）。