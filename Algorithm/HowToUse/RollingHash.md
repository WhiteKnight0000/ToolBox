# Rolling Hash & Twin Rolling Hash 仕様書兼説明書

## 1. 概要

本ライブラリは、文字列の先頭および末尾に対する文字・文字列の追加・削除を動的に行いながらハッシュ値を維持する **Rolling Hash（ローリングハッシュ）** のC++実装です。

- **参考文献**:
  - [String Hashing - Algorithms for Competitive Programming](https://cp-algorithms.com/string/string-hashing.html)
  - [安全で爆速なRollingHashの話 - Qiita](https://qiita.com/keymoon/items/11fac5627672a6d6a9f6)

単一の法（Modulus）を用いる `RollingHashGeneric` と、衝突確率を低減するために2つの異なる法を併用する `TwinRollingHashGeneric`、および英小文字向けの型エイリアス `rolling_hash` を提供します。

---

## 2. 前提条件・依存関係

本コードを使用するには、以下の標準ライブラリおよび独自の型・クラスが事前に定義されている必要があります。

- **標準ライブラリ**: `<deque>`, `<string>`, `<utility>`
- **独自定義型**:
  - `i64`: 64ビット符号付き整数型（例: `using i64 = long long;`）
  - `pi64`: `i64` のペア型（例: `using pi64 = std::pair<i64, i64>;`）
  - `modI64<Modulus>`: 法 `Modulus` 上での剰余演算を行う Modint クラス。以下のメンバ・演算子をサポートしている必要があります。
    - 加減乗算演算子（`+=`, `-=`, `*=`, `*`）
    - `.pow(n)`: べき乗計算
    - `.inv()`: 乗法逆元の計算
    - `.value()`: 内部の `i64` 値の取得

---

## 3. アルゴリズムと数式定義

長さ $N$ の文字列 $S = s_0 s_1 \dots s_{N-1}$ に対し、本実装におけるハッシュ値 $H(S)$ は以下の多項式ローリングハッシュとして定義されます。

$$H(S) = \left( \sum_{i=0}^{N-1} (s_i - \text{Initial}) \cdot \text{Prime}^i \right) \bmod \text{Modulus}$$

内部では `std::deque<char>` を用いて現在の文字列を保持しており、先頭・末尾への追加および削除に応じてハッシュ値を差分更新します。

---

## 4. クラス・型仕様

### 4.1 `RollingHashGeneric`

単一の法を用いてローリングハッシュを管理する汎用テンプレートクラスです。

```cpp
template<i64 Modulus, i64 Prime, char Initial>
class RollingHashGeneric
```

#### テンプレート引数
| 引数名 | 型 | 説明 |
| :--- | :--- | :--- |
| `Modulus` | `i64` | ハッシュ計算の法。`Prime` と互いに素である必要があります（通常は大きな素数を指定）。 |
| `Prime` | `i64` | 基数。対象文字種の範囲（最大文字コード $-\ \text{Initial}$）以上の値を指定します。 |
| `Initial` | `char` | 基準となる文字。各文字 $c$ は $c - \text{Initial}$ に変換されます。 |

#### メンバ関数
| 関数シグネチャ | 説明 |
| :--- | :--- |
| `RollingHashGeneric()` | コンストラクタ。空文字列（ハッシュ値 $0$）で初期化します。 |
| `void push_front(char c)` | 文字列の先頭に1文字 `c` を追加し、ハッシュ値を更新します。 |
| `void push_front(string val)` | 文字列の先頭に文字列 `val` を追加します（`val` の文字順は維持されます）。 |
| `void push_back(char c)` | 文字列の末尾に1文字 `c` を追加し、ハッシュ値を更新します。 |
| `void push_back(string val)` | 文字列の末尾に文字列 `val` を追加します。 |
| `void pop_front(i64 count = 1)` | 文字列の先頭から最大 `count` 文字を削除します。文字列が空になった時点で終了します。 |
| `void pop_back(i64 count = 1)` | 文字列の末尾から最大 `count` 文字を削除します。文字列が空になった時点で終了します。 |
| `i64 get_hash()` | 現在のハッシュ値を `i64` 型で返します。 |

---

### 4.2 `TwinRollingHashGeneric`

2つの異なる法（`Modulus1`, `Modulus2`）で `RollingHashGeneric` を並列管理し、ハッシュ衝突のリスクを大幅に低減するテンプレートクラスです。

```cpp
template<i64 Modulus1, i64 Modulus2, i64 Prime, char Initial>
class TwinRollingHashGeneric
```

#### テンプレート引数
| 引数名 | 型 | 説明 |
| :--- | :--- | :--- |
| `Modulus1` | `i64` | 1つ目のハッシュ計算の法。 |
| `Modulus2` | `i64` | 2つ目のハッシュ計算の法（`Modulus1` と異なる値を推奨）。 |
| `Prime` | `i64` | 共通の基数。 |
| `Initial` | `char` | 共通の基準文字。 |

#### メンバ関数
`RollingHashGeneric` と同名の操作メソッドに加え、比較演算子を提供します。

| 関数シグネチャ | 説明 |
| :--- | :--- |
| `TwinRollingHashGeneric()` | コンストラクタ。2つのハッシュを空文字列で初期化します。 |
| `void push_front(char c)` / `(string val)` | 両方のハッシュの先頭に文字・文字列を追加します。 |
| `void push_back(char c)` / `(string val)` | 両方のハッシュの末尾に文字・文字列を追加します。 |
| `void pop_front(i64 count = 1)` | 両方のハッシュの先頭から最大 `count` 文字を削除します。 |
| `void pop_back(i64 count = 1)` | 両方のハッシュの末尾から最大 `count` 文字を削除します。 |
| `pi64 get_hash()` | 2つのハッシュ値のペア `(rh1.get_hash(), rh2.get_hash())` を返します。 |
| `bool operator==(TwinRollingHashGeneric& trh)` | 2つのインスタンスのハッシュ値が両方とも一致する場合に `true` を返します。 |

---

### 4.3 型エイリアス `rolling_hash`

英小文字（`'a'` 〜 `'z'`）を扱うための標準プリセットです。

```cpp
typedef TwinRollingHashGeneric<100000007, 700000001, 37, 'a' - 1> rolling_hash;
```

- **Modulus1**: $100000007$
- **Modulus2**: $700000001$
- **Prime**: $37$
- **Initial**: `'a' - 1`（`'a'` が $1$、`'z'` が $26$ にマッピングされます）

---

## 5. 計算量

現在の文字列の長さを $N$、法を $M$、追加する文字列の長さを $L$、削除する文字数を $K$ とします。

| 操作 | 時間計算量 | 備考 |
| :--- | :--- | :--- |
| `push_front(char)` | $O(1)$ | |
| `push_front(string)` | $O(L)$ | |
| `push_back(char)` | $O(\log N)$ | 内部で `pow(str.size())` を呼び出すため |
| `push_back(string)` | $O(L \log(N + L))$ | |
| `pop_front(count)` | $O(\min(K, N) \log M)$ | 1文字ごとに `inv()` を呼び出すため |
| `pop_back(count)` | $O(\min(K, N) \log N)$ | 1文字ごとに `pow(str.size())` を呼び出すため |
| `get_hash()` / `operator==` | $O(1)$ | |

- **空間計算量**: $O(N)$（内部の `std::deque<char>` が現在の文字列を保持するため）

---

## 6. 使用例

```cpp
#include <iostream>
#include <string>

int main() {
    rolling_hash rh1, rh2;

    // 文字列の追加
    rh1.push_back("abc");      // "abc"
    rh1.push_front("xy");      // "xyabc"

    rh2.push_back("xyabcd");   // "xyabcd"
    rh2.pop_back(1);           // "xyabc"

    // ハッシュ値の比較
    if (rh1 == rh2) {
        std::cout << "Match!" << std::endl;
    }

    // ペアとしてハッシュ値を取得
    pi64 h = rh1.get_hash();
    std::cout << "Hash: (" << h.first << ", " << h.second << ")" << std::endl;

    return 0;
}
```

---

## 7. 注意事項・制約

1. **`Initial` の文字を含めないこと**
   - 文字列中に `Initial` と同じ文字が含まれると、$c - \text{Initial} = 0$ となり、末尾にその文字が追加・削除されてもハッシュ値が変化しなくなります（衝突の原因になります）。必ず入力文字列に出現しない文字（例: 英小文字のみなら `'a' - 1`）を指定してください。
2. **Hack耐性について**
   - 本実装は固定の法および基数を使用しているため、**Hack（意図的な衝突ケースの作成）がない環境**での使用を想定しています。Codeforces等のHackが存在する環境で使用する場合は、実行時に乱数で基数や法を決定するなどの対策が必要です。
3. **`operator==` の引数について**
   - `TwinRollingHashGeneric::operator==` の引数は非 `const` 参照（`TwinRollingHashGeneric&`）として定義されているため、`const` オブジェクトや一時オブジェクトとの比較はできません。必要に応じて `const` 修飾を追加してください。