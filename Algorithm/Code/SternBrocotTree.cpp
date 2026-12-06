/**
 * Stern-Brocot-Tree
 * Author: WhiteKnight
 * Verify : https://yukicoder.me/problems/no/1936
 * YukiCoderで実行する都合上i64にしてあるが、i128で運用すること推奨。分母10^9までかつ、1より小さい分数ならこれでも行ける
 */

struct Rational{
    i64 num;
    i64 dom;
};

struct SternBrocotTree{
private:
    //max_dom:included,val:included
    //first:左,second:右
    pair<Rational,Rational> get_nearest(i64 max_dom, Rational val){
        assert(val.dom > 0);
        assert(max_dom >= 1);
        Rational l = {0,1};
        Rational r = {1,0};
        Rational cur = {1,1};
        pair<Rational,Rational> res = { cur,cur };
        while (true)
        {
            if(cur.num*val.dom < val.num*cur.dom){
                //to right
                i64 dp_x = (cur.dom*val.num - cur.num*val.dom)/(r.num*val.dom - r.dom*val.num);
                if((cur.dom*val.num - cur.num*val.dom) != (r.num*val.dom - r.dom*val.num)){
                    dp_x++;
                }
                bool stopper = false;
                if(r.dom > 0){
                    stopper = (max_dom - cur.dom) / r.dom < dp_x;
                    eqmin(dp_x, (max_dom - cur.dom) / r.dom);
                }
                assert(dp_x >= 0);
                if(dp_x == 0){
                    break;
                }
                cur.num += dp_x * r.num;
                cur.dom += dp_x * r.dom;
                l.num = cur.num - r.num;
                l.dom = cur.dom - r.dom;
                if(stopper){
                    res.first = cur;
                    break;
                }else{
                    res.first = l;
                    res.second = cur;
                }
            }else if(cur.num*val.dom == val.num*cur.dom){
                res.first = cur;
                res.second = cur;
                return res;
            }else{
                //to left
                i64 dp_x = (cur.num*val.dom - val.num*cur.dom)/(val.num*l.dom-l.num*val.dom);
                if((cur.num*val.dom - val.num*cur.dom) != (val.num*l.dom-l.num*val.dom)){
                   dp_x++; 
                }
                bool stopper = (max_dom - cur.dom) / l.dom < dp_x;
                eqmin(dp_x, (max_dom - cur.dom) / l.dom);
                assert(dp_x >= 0);
                if(dp_x == 0){
                    break;
                }
                cur.num += dp_x * l.num;
                cur.dom += dp_x * l.dom;
                r.num = cur.num - l.num;
                r.dom = cur.dom - l.dom;
                if(stopper){
                    res.second = cur;
                    break;
                }else{
                    res.second = r;
                    res.first = cur;
                }
            }
        }
        return res;
    }

public:
    //max_dom:included,val:included
    Rational left_nearest(i64 max_dom, Rational val){
        auto res = get_nearest(max_dom,val);
        return res.first;
    }

    //max_dom:included,val:included
    Rational right_nearest(i64 max_dom, Rational val){
        auto res = get_nearest(max_dom,val);
        return res.second;
    }
};