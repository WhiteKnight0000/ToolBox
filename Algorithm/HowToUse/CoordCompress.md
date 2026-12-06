# CoordCompress 仕様書兼説明書

## 1. 概要

本ライブラリは、任意の64ビット整数列に対して **座標圧縮（0-indexed）** およびその復元（逆変換）を行うC++実装です。

- **Verify**: [ABC439 E - AtCoder](https://atcoder.jp/contests/abc439/tasks/abc439_e)（`compress`）

ハッシュテーブル（`std::unordered_map`）を用いて高速な圧縮を行う `CoordCompresser` と、二分探索（`std::ranges::lower_bound`）を用いて省メモリに実装された `CoordCompressMini` の2つの構造体を提供します。

---

## 2. 前提条件・依存関係

本コードを使用するには、**C++20 以降**のコンパイラ環境、および以下の標準ライブラリ・独自型が事前に定義されている必要があります。

- **標準ライブラリ**: `<vector>`, `<unordered_map>`, `<algorithm>`, `<iterator>`, `<cassert>`
- **名前空間**: `std`（`unordered_map`, `ranges`, `unique` 等が名前空間修飾なしで利用可能であること）
- **独自定義型**:
  - `i64`: 64ビット符号付き整数型（例: `using i64 = long long;`）
  - `vi64`: `i64` の動的配列型（例: `using vi64 = std::vector<i64>;`）

---

## 3. アルゴリズムと定義

長さ $N$ の整数列 $A = (a_0, a_1, \dots, a_{N-1})$ に含まれる相異なる要素を昇順に並べた列を $U = (u_0, u_1, \dots, u_{K-1})$（$u_0 < u_1 < \dots < u_{K-1}$、$K \le N$）とします。

座標圧縮は、元の値 $u_i$ を $0$-indexed の順位 $i \in \{0, 1, \dots, K-1\}$ へ写像する操作であり、復元はその逆写像 $i \mapsto u_i$ として定義されます。

- **`CoordCompresser`**: 配列 $U$ を構築した後、各要素の順位を `std::unordered_map` に事前登録することで、圧縮クエリを期待 $O(1)$ で処理します。
- **`CoordCompressMini`**: 配列 $U$ のみを保持し、圧縮クエリ時に `std::ranges::lower_bound` による二分探索を行うことで、$O(\log K)$ で処理します。

---

## 4. 構造体仕様

### 4.1 `CoordCompresser`

`std::unordered_map` を用いて、期待 $O(1)$ で圧縮・復元を行う構造体です。

```cpp
struct CoordCompresser
```

#### メンバ関数
| 関数シグネチャ | 説明 |
| :--- | :--- |
| `CoordCompresser(vi64& vec)` | コンストラクタ。与えられた配列 `vec` の要素をソート・重複除去し、圧縮テーブルと復元テーブルを構築します。 |
| `i64 compress(i64 val)` | 元の値 `val` に対応する圧縮後の値（$0$-indexed）を返します。`val` が初期化時の配列に含まれていない場合、`assert` により異常終了します。 |
| `vi64 compress(vi64 vec)` | 配列 `vec` の各要素を圧縮した新しい配列を返します。 |
| `i64 decompress(i64 val)` | 圧縮後の値 `val` に対応する元の値を返します。`val >= size()` の場合、`assert` により異常終了します。 |
| `i64 size()` | 圧縮後の座標の種類数（ユニークな要素数 $K$）を返します。 |

---

### 4.2 `CoordCompressMini`

`std::vector` と二分探索のみで構成された軽量な座標圧縮構造体です。

```cpp
struct CoordCompressMini
```

#### メンバ変数
| 変数名 | 型 | 説明 |
| :--- | :--- | :--- |
| `decompress_` | `vi64` | 復元用の配列（`public` メンバ）。 |

#### メンバ関数
| 関数シグネチャ | 説明 |
| :--- | :--- |
| `CoordCompressMini(vi64 vec)` | コンストラクタ。与えられた配列 `vec` から復元用配列 `decompress_` を構築します（※注意事項参照）。 |
| `i64 compress(i64 val)` | `decompress_` に対して `std::ranges::lower_bound` を行い、`val` 以上の最小要素のインデックス（$0$-indexed）を返します。 |
| `i64 decompress(i64 val)` | 圧縮後の値 `val` に対応する元の値 `decompress_[val]` を返します。範囲外チェックは行いません。 |

---

## 5. 計算量

初期化時の配列長を $N$、ユニークな要素数を $K$（$K \le N$）、配列一括圧縮時の配列長を $M$ とします。

### `CoordCompresser`

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| コンストラクタ | 期待 $O(N \log N)$ | ソートに $O(N \log N)$、ハッシュテーブル構築に期待 $O(K)$ |
| `compress(i64)` | 期待 $O(1)$ | `std::unordered_map` 参照（最悪 $O(K)$） |
| `compress(vi64)` | 期待 $O(M)$ | 要素ごとに `compress(i64)` を呼び出す |
| `decompress(i64)` | $O(1)$ | 配列のランダムアクセス |
| `size()` | $O(1)$ | |

- **空間計算量**: $O(K)$

### `CoordCompressMini`

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| コンストラクタ | $O(N \log N)$ | ソートに $O(N \log N)$ |
| `compress(i64)` | $O(\log N)$ | `std::ranges::lower_bound` による二分探索（重複除去後は $O(\log K)$） |
| `decompress(i64)` | $O(1)$ | 配列のランダムアクセス |

- **空間計算量**: $O(N)$（重複除去後は $O(K)$）

---

## 6. 使用例

```cpp
#include <iostream>
#include <vector>

int main() {
    vi64 a = {1000000000, -50, 42, 1000000000, 42};

    // CoordCompresser の使用例
    CoordCompresser cc(a);

    std::cout << "Unique count: " << cc.size() << std::endl; // 3

    // 単一要素の圧縮と復元
    i64 c = cc.compress(42);          // 1
    i64 orig = cc.decompress(c);      // 42

    // 配列の一括圧縮
    vi64 compressed = cc.compress(a); // {2, 0, 1, 2, 1}
    for (i64 x : compressed) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    return 0;
}
```

---

## 7. 注意事項・制約

1. **`CoordCompresser::compress` の未登録値と `assert`**
   - `CoordCompresser::compress(i64 val)` は、コンストラクタに渡した配列に含まれない値を指定すると `assert` で停止します。未登録の値に対して「その値以上の最小インデックス」を取得したい場合は `CoordCompressMini` のように二分探索を用いる必要があります。
2. **ハッシュ衝突（Hack耐性）について**
   - `CoordCompresser` は内部で `std::unordered_map` を使用しているため、Codeforces 等の Hack が存在する環境では特定の入力によって最悪計算量 $O(K)$ / クエリ（全体 $O(N^2)$）に悪化する可能性があります。Hack が懸念される環境では二分探索ベースの実装を使用してください。
3. **コンストラクタ引数の参照について**
   - `CoordCompresser` のコンストラクタは非 `const` 参照（`vi64&`）を受け取るため、一時オブジェクト（右辺値）や `const` 配列を直接渡すことはできません。必要に応じて `const vi64&` に変更してください。