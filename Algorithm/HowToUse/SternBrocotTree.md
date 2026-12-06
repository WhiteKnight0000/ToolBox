# Stern-Brocot Tree 仕様書兼説明書

## 1. 概要

本ライブラリは、正の有理数に対して、指定された分母の上限以下で最も近い有理数（既約分数）を高速に求める **Stern-Brocot Tree（シュターン・ブロコ木）** のC++実装です。

- **Verify**: [yukicoder No.1936](https://yukicoder.me/problems/no/1936)

有理数を表現する構造体 `Rational` と、Stern-Brocot木上での探索を行う `SternBrocotTree` 構造体を提供します。指定した有理数 `val` に対し、分母が `max_dom` 以下で `val` 以下となる最大の有理数（左側の最寄り）、および `val` 以上となる最小の有理数（右側の最寄り）を求めることができます。

---

## 2. 前提条件・依存関係

本コードを使用するには、以下の標準ライブラリおよび独自の型・関数が事前に定義されている必要があります。

- **標準ライブラリ**: `<utility>` (`std::pair`), `<cassert>` (`assert`)
- **独自定義型**:
  - `i64`: 64ビット符号付き整数型（例: `using i64 = long long;`）
    - ※オーバーフロー防止のため、`__int128_t` などの128ビット整数型（`i128`）での運用を推奨します（詳細は「7. 注意事項・制約」を参照）。
- **独自定義関数**:
  - `eqmin(a, b)`: `a = std::min(a, b)` を行う関数（例: `template<class T> bool eqmin(T& a, const T& b) { if (a > b) { a = b; return true; } return false; }`）

---

## 3. アルゴリズムと数式定義

Stern-Brocot木は、すべての正の既約分数がちょうど1回ずつ現れる無限二分探索木です。

探索区間を左端 $\frac{l_{\text{num}}}{l_{\text{dom}}}$ と右端 $\frac{r_{\text{num}}}{r_{\text{dom}}}$ で管理し、初期状態として以下を設定します。

$$l = \frac{0}{1}, \quad r = \frac{1}{0}, \quad \text{cur} = \frac{1}{1}$$

任意のノード $\text{cur}$ は、その左右の境界の中間数（mediant） $\frac{l_{\text{num}} + r_{\text{num}}}{l_{\text{dom}} + r_{\text{dom}}}$ として表されます。本実装では、目的の有理数 $\text{val} = \frac{p}{q}$ との大小比較を行い、同じ方向（右または左）へ連続して移動するステップ数 $d$ を一括で計算することで探索を高速化しています。

- **右方向への移動** ($\text{cur} < \text{val}$ のとき):
  $$\text{cur}' = \frac{\text{cur}_{\text{num}} + d \cdot r_{\text{num}}}{\text{cur}_{\text{dom}} + d \cdot r_{\text{dom}}}$$
- **左方向への移動** ($\text{cur} > \text{val}$ のとき):
  $$\text{cur}' = \frac{\text{cur}_{\text{num}} + d \cdot l_{\text{num}}}{\text{cur}_{\text{dom}} + d \cdot l_{\text{dom}}}$$

各ステップで分母が上限 `max_dom` を超えない範囲に $d$ を制限しながら探索を進め、分母の上限に達した時点、または $\text{cur} = \text{val}$ となった時点で探索を終了し、左右の最寄りの既約分数を返します。

---

## 4. クラス・型仕様

### 4.1 `Rational`

有理数（分数）を表現する構造体です。

```cpp
struct Rational {
    i64 num;
    i64 dom;
};
```

#### メンバ変数
| 変数名 | 型 | 説明 |
| :--- | :--- | :--- |
| `num` | `i64` | 分子（Numerator）。 |
| `dom` | `i64` | 分母（Denominator）。 |

---

### 4.2 `SternBrocotTree`

Stern-Brocot木を用いて最寄りの有理数を探索する構造体です。

```cpp
struct SternBrocotTree
```

#### メンバ関数（Public）
| 関数シグネチャ | 説明 |
| :--- | :--- |
| `Rational left_nearest(i64 max_dom, Rational val)` | 分母が `max_dom` 以下（`max_dom` を含む）の既約分数のうち、`val` 以下（`val` を含む）で最大の有理数を返します。 |
| `Rational right_nearest(i64 max_dom, Rational val)` | 分母が `max_dom` 以下（`max_dom` を含む）の既約分数のうち、`val` 以上（`val` を含む）で最小の有理数を返します。 |

#### メンバ関数（Private）
| 関数シグネチャ | 説明 |
| :--- | :--- |
| `pair<Rational, Rational> get_nearest(i64 max_dom, Rational val)` | `left_nearest` と `right_nearest` の結果をペア `(左の最寄り, 右の最寄り)` として同時に計算して返します。 |

---

## 5. 計算量

分母の上限を $M = \text{max\_dom}$、入力の有理数を $\text{val} = \frac{p}{q}$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| `left_nearest(max_dom, val)` | $O(\log(\max(M, p, q)))$ | ユークリッドの互除法と同様にステップ数が対数で抑えられる |
| `right_nearest(max_dom, val)` | $O(\log(\max(M, p, q)))$ | 同上 |

- **空間計算量**: $O(1)$

---

## 6. 使用例

```cpp
#include <iostream>
#include <utility>
#include <cassert>
#include <algorithm>

using i64 = long long;

template<class T>
bool eqmin(T& a, const T& b) {
    if (a > b) { a = b; return true; }
    return false;
}

// ここに Rational および SternBrocotTree の定義を配置

int main() {
    SternBrocotTree sbt;

    // 3/7 に最も近い、分母が 5 以下の有理数を求める
    Rational target = {3, 7};
    i64 max_dom = 5;

    Rational left = sbt.left_nearest(max_dom, target);
    Rational right = sbt.right_nearest(max_dom, target);

    // left: 2/5 (= 0.4), right: 1/2 (= 0.5)
    std::cout << "Left nearest:  " << left.num << "/" << left.dom << std::endl;
    std::cout << "Right nearest: " << right.num << "/" << right.dom << std::endl;

    return 0;
}
```

---

## 7. 注意事項・制約

1. **オーバーフロー対策と `i128` の推奨**
   - 内部の大小比較やステップ数計算において、分子と分母の乗算（例: `cur.num * val.dom`）が発生します。
   - `i64` のまま使用する場合、**分母が $10^9$ 以下かつ $1$ 未満の分数**であればオーバーフローせずに動作しますが、それ以外のケースではオーバーフローの危険があります。競技プログラミング環境等で利用可能な場合は、`i64` を `__int128_t`（`i128`）に置き換えて運用することを強く推奨します。
2. **引数の制約**
   - `val.dom > 0` および `max_dom >= 1` を満たす必要があります（違反すると `assert` により異常終了します）。
   - `val` は**正の有理数**（`val.num > 0`）を前提としています。`val.num <= 0` を渡した場合、内部の除算でゼロ除算が発生したり、意図しない結果を返したりする可能性があります。
3. **境界値（`val` が `max_dom` を超える整数部を持つ場合など）**
   - `val` が非常に大きく、`right_nearest` が探索範囲の上限を超える場合、右側の境界として表現上の無限大である `{1, 0}` が返る可能性があります。必要に応じて呼び出し側で `dom == 0` の判定を行ってください。