/**
 * Coord Compresser(0-indexed)
 * Author : WhiteKnight
 * Verify(compress) : https://atcoder.jp/contests/abc439/tasks/abc439_e
 */

struct CoordCompresser {
private:
    unordered_map<i64, i64> compress_;
    vi64 decompress_;
public:
    //O(N)
    CoordCompresser(vi64& vec) : decompress_(vec.size()) {
        decompress_ = vec;
        ranges::sort(decompress_);
        decompress_.erase(unique(decompress_.begin(), decompress_.end()), decompress_.end());
        for (i64 i = 0; i < decompress_.size(); i++)
        {
            compress_[decompress_[i]] = i;
        }
    }

    //O(1)
    i64 compress(i64 val) {
        assert(compress_.find(val) != compress_.end());
        return compress_[val];
    }

    //O(vec.size())
    vi64 compress(vi64 vec) {
        for (i64 i = 0; i < vec.size(); i++)
        {
            vec[i] = compress(vec[i]);
        }
        return vec;
    }

    //O(1)
    i64 decompress(i64 val) {
        assert(val < decompress_.size());
        return decompress_[val];
    }

    i64 size() {
        return decompress_.size();
    }
};

struct CoordCompressMini {
    vi64 decompress_;
    //O(NlogN)
    CoordCompressMini(vi64 vec) : decompress_(vec.size()) {
        decompress_ = vec;
        ranges::sort(decompress_);
        decompress_.erase(unique(decompress_.begin(),decompress_.end()),decompress_.end());
    }

    //O(logN)
    i64 compress(i64 val) {
        auto it = ranges::lower_bound(decompress_, val);
        return std::distance(decompress_.begin(), it);
    }

    //O(1)
    i64 decompress(i64 val) {
        return decompress_[val];
    }
};