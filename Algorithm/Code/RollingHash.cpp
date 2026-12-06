/*
* Rolling Hash & Twin Rolling Hash
* Author : WhiteKnight
* 参考 : https://cp-algorithms.com/string/string-hashing.html
* 　　 : https://qiita.com/keymoon/items/11fac5627672a6d6a9f6
* Note : Hackなし想定
*        Initial自体を含んではいけない
*/

//Initialを0として連続部分を指定,PrimeはInitialからの区間以上
template<i64 Modulus, i64 Prime, char Initial>
class RollingHashGeneric {
    using rh_mi64 = modI64<Modulus>;
private:
    deque<char> str;
    rh_mi64 hash_val;
public:
    RollingHashGeneric() {
        str = deque<char>();
        hash_val = rh_mi64(0);
    }

    void push_front(string val) {
        for (i64 i = val.size() - 1; i >= 0; i--)
        {
            auto c = val[i];
            push_front(c);
        }
    }

    void push_front(char c) {
        hash_val *= rh_mi64(Prime);
        hash_val += rh_mi64(c - Initial);
        str.push_front(c);
    }

    void push_back(string val) {
        for (auto&& c : val)
        {
            push_back(c);
        }
    }

    void push_back(char c) {
        hash_val += rh_mi64(c - Initial) * rh_mi64(Prime).pow(str.size());
        str.push_back(c);
    }

    void pop_back(i64 count = 1) {
        while (!str.empty() && count > 0)
        {
            auto cur = str.back();
            str.pop_back();
            hash_val -= rh_mi64(cur - Initial) * rh_mi64(Prime).pow(str.size());
            count--;
        }
    }

    void pop_front(i64 count = 1) {
        while (!str.empty() && count > 0)
        {
            auto cur = str.front();
            str.pop_front();
            hash_val -= rh_mi64(cur - Initial);
            hash_val *= rh_mi64(Prime).inv();
            count--;
        }
    }

    i64 get_hash() {
        return hash_val.value();
    }
};

//Initialを0として連続部分を指定,PrimeはInitialからの区間以上
template<i64 Modulus1, i64 Modulus2, i64 Prime, char Initial>
class TwinRollingHashGeneric {
    using rolling_hash_alpha = RollingHashGeneric<Modulus1, Prime, Initial>;
    using rolling_hash_beta = RollingHashGeneric<Modulus2, Prime, Initial>;
private:
    rolling_hash_alpha rh1;
    rolling_hash_beta rh2;
public:
    TwinRollingHashGeneric() {
        rh1 = rolling_hash_alpha();
        rh2 = rolling_hash_beta();
    }
    void push_front(char c) {
        rh1.push_front(c);
        rh2.push_front(c);
    }
    void push_back(char c) {
        rh1.push_back(c);
        rh2.push_back(c);
    }
    void push_front(string val) {
        rh1.push_front(val);
        rh2.push_front(val);
    }
    void push_back(string val) {
        rh1.push_back(val);
        rh2.push_back(val);
    }
    void pop_front(i64 count = 1) {
        rh1.pop_front(count);
        rh2.pop_front(count);
    }
    void pop_back(i64 count = 1) {
        rh1.pop_back(count);
        rh2.pop_back(count);
    }
    pi64 get_hash() {
        return pi64(rh1.get_hash(),rh2.get_hash());
    }
    bool operator==(TwinRollingHashGeneric& trh) {
        return (trh.rh1.get_hash() == rh1.get_hash()) && (trh.rh2.get_hash() == rh2.get_hash());
    }
};

typedef TwinRollingHashGeneric<100000007, 700000001, 37, 'a' - 1> rolling_hash;