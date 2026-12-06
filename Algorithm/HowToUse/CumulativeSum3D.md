# CumulativeSum3D 仕様書兼説明書

## 1. 概要

本ライブラリは、3次元配列上の任意の直方体領域（閉区間直積）の総和を前計算によって高速に求める **3次元累積和（3D Cumulative Sum）** のC++実装です。

- **Verify**:
  - [ABC366 D - Cuboid Sum Query (AtCoder)](https://atcoder.jp/contests/abc366/tasks/abc366_d)

外部インターフェースはすべて **0-indexed** で統一されており、内部の配列を **1-indexed**（サイズ $+1$ のゼロパディング）で管理することで、境界条件の分岐をなくし安全かつ高速なクエリ処理を実現しています。

---

## 2. 前提条件・依存関係

本コードを使用するには、以下の標準ライブラリおよび独自の型エイリアスが事前に定義されている必要があります。

- **標準ライブラリ**: `<vector>`
- **独自定義型**:
  - `i64`: 64ビット符号付き整数型（例: `using i64 = long long;`）
  - `vv<T>`: 2次元 `std::vector` の型エイリアス（例: `template<typename T> using vv = std::vector<std::vector<T>>;`）
  - `vvv<T>`: 3次元 `std::vector` の型エイリアス（例: `template<typename T> using vvv = std::vector<vv<T>>;`）
- **型 `T` の要件**:
  - デフォルト初期化 `T{}` によって加法単位元（$0$）が生成されること
  - 加減算演算子（`+`, `-`, `+=`）が定義されていること（アーベル群をなす型）

---

## 3. アルゴリズムと数式定義

サイズ $X \times Y \times Z$ の3次元配列 $A$（0-indexed）に対し、原点 $(0, 0, 0)$ から $(x, y, z)$ までの閉区間直積 $[0, x] \times [0, y] \times [0, z]$ の累積和 $S(x, y, z)$ は以下のように定義されます。

$$S(x, y, z) = \sum_{i=0}^{x} \sum_{j=0}^{y} \sum_{k=0}^{z} A[i][j][k]$$

内部では 1-indexed の配列 `data` を用い、包除原理に基づいて以下の漸化式で前計算（`build`）を行います。

$$\begin{aligned}
\text{data}[x][y][z] \mathrel{+}=&\ \text{data}[x-1][y][z] + \text{data}[x][y-1][z] + \text{data}[x][y][z-1] \\
& - \text{data}[x-1][y-1][z] - \text{data}[x-1][y][z-1] - \text{data}[x][y-1][z-1] \\
& + \text{data}[x-1][y-1][z-1]
\end{aligned}$$

構築後、任意の直方体領域 $[l_x, r_x] \times [l_y, r_y] \times [l_z, r_z]$ の総和も同様に包除原理を用いて $O(1)$ で計算されます。

$$\begin{aligned}
\sum_{i=l_x}^{r_x} \sum_{j=l_y}^{r_y} \sum_{k=l_z}^{r_z} A[i][j][k] =&\ S(r_x, r_y, r_z) \\
& - S(l_x-1, r_y, r_z) - S(r_x, l_y-1, r_z) - S(r_x, r_y, l_z-1) \\
& + S(l_x-1, l_y-1, r_z) + S(l_x-1, r_y, l_z-1) + S(r_x, l_y-1, l_z-1) \\
& - S(l_x-1, l_y-1, l_z-1)
\end{aligned}$$

---

## 4. クラス・型仕様

### 4.1 `CumulativeSum3D`

3次元累積和を管理する汎用テンプレート構造体です。

```cpp
template<typename T>
struct CumulativeSum3D
```

#### テンプレート引数
| 引数名 | 説明 |
| :--- | :--- |
| `T` | 格納する要素および累積和の型（例: `i64`, `int`, `double` 等）。 |

#### メンバ関数
| 関数シグネチャ | 説明 |
| :--- | :--- |
| `CumulativeSum3D(i64 x_size, i64 y_size, i64 z_size)` | コンストラクタ。サイズ `x_size` $\times$ `y_size` $\times$ `z_size` の3次元領域を `T{}` で初期化します。 |
| `void set(i64 x, i64 y, i64 z, T val)` | 座標 $(x, y, z)$（0-indexed）に値 `val` を設定します。**`build()` 実行前のみ**呼び出し可能です。 |
| `void build()` | 設定された値から3次元累積和テーブルを構築します。すべての `set()` 完了後に**1度だけ**呼び出します。 |
| `T cumu(i64 x, i64 y, i64 z)` | 閉区間直積 $[0, x] \times [0, y] \times [0, z]$ の総和を返します。**`build()` 実行後のみ**呼び出し可能です。 |
| `T cumu(i64 lx, i64 rx, i64 ly, i64 ry, i64 lz, i64 rz)` | 閉区間直積 $[l_x, r_x] \times [l_y, r_y] \times [l_z, r_z]$ の総和を返します。**`build()` 実行後のみ**呼び出し可能です。 |

---

## 5. 計算量

3次元配列の各軸のサイズを $X = \text{x\_size}$, $Y = \text{y\_size}$, $Z = \text{z\_size}$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| コンストラクタ | $O(X Y Z)$ | 配列の確保および初期化 |
| `set(x, y, z, val)` | $O(1)$ | |
| `build()` | $O(X Y Z)$ | 3重ループによる累積和の構築 |
| `cumu(x, y, z)` | $O(1)$ | |
| `cumu(lx, rx, ly, ry, lz, rz)` | $O(1)$ | 内部で `cumu(x, y, z)` を8回呼び出す |

- **空間計算量**: $O(X Y Z)$（内部でサイズ $(X+1) \times (Y+1) \times (Z+1)$ の3次元配列を保持するため）

---

## 6. 使用例

```cpp
#include <iostream>
#include <vector>

using i64 = long long;
template<typename T> using vv = std::vector<std::vector<T>>;
template<typename T> using vvv = std::vector<vv<T>>;

int main() {
    i64 X = 3, Y = 3, Z = 3;
    CumulativeSum3D<i64> cs(X, Y, Z);

    // 1. 値のセット (0-indexed)
    cs.set(0, 0, 0, 1);
    cs.set(1, 1, 1, 5);
    cs.set(2, 2, 2, 10);

    // 2. 累積和の構築
    cs.build();

    // 3. 原点からの累積和を取得: [0, 1] x [0, 1] x [0, 1]
    // 1 + 5 = 6
    std::cout << "Sum [0..1]^3: " << cs.cumu(1, 1, 1) << std::endl;

    // 4. 任意区間の累積和を取得: [1, 2] x [1, 2] x [1, 2]
    // 5 + 10 = 15
    std::cout << "Sum [1..2]^3: " << cs.cumu(1, 2, 1, 2, 1, 2) << std::endl;

    return 0;
}
```

---

## 7. 注意事項・制約

1. **操作の順序（静的データ構造）**
   - `set()` は必ず `build()` の**前**に、`cumu()` は必ず `build()` の**後**に呼び出してください。
   - `build()` は内部配列 `data` を直接書き換える（in-place 更新）ため、**2回以上呼び出すと正しい結果が得られなくなります**。また、`build()` 後の値の動的更新には対応していません。
2. **インデックスの範囲と閉区間指定**
   - 外部からの座標指定はすべて **0-indexed** かつ **閉区間** です。
   - `set(x, y, z, val)` および `cumu(x, y, z)` では $0 \le x < X$, $0 \le y < Y$, $0 \le z < Z$ を満たす必要があります（範囲外アクセスのチェックは行いません）。
   - `cumu(lx, rx, ly, ry, lz, rz)` では $0 \le l_x \le r_x < X$（$y, z$ も同様）を満たす必要があります。なお、$l_x = 0$ の場合でも内部で `lx - 1` が 1-indexed の `0`（ゼロパディング領域）を参照するため安全に動作します。
3. **オーバーフローへの注意**
   - 累積和の総和が型 `T` の表現範囲を超えないよう注意してください。要素の値が `int` 型に収まる場合でも、総和が大きくなる可能性がある場合は `CumulativeSum3D<i64>` のように64ビット整数型を使用することを推奨します。