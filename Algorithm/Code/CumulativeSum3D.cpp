/*
* Cumulative Sum 3D
* Author : WhiteKnight
* Submit : Cuboid Sum Query(https://atcoder.jp/contests/abc366/tasks/abc366_d)
*/

//外部から見たら0-indexedで作用し、内部dataは1-indexed
template<typename T>
struct CumulativeSum3D {
private:
    i64 Nx, Ny, Nz;
    vvv<T> data;//1-indexed
public:
    CumulativeSum3D(i64 x_size, i64 y_size, i64 z_size) : Nx(x_size + 1), Ny(y_size + 1), Nz(z_size + 1), data(Nx, vv<T>(Ny, vector<T>(Nz, T{}))) {

    }

    //0-indexed
    //build前のみ
    void set(i64 x, i64 y, i64 z, T val) {
        x++; y++; z++;
        data[x][y][z] = val;
    }

    void build() {
        for (i64 x = 1; x < Nx; x++)
        {
            for (i64 y = 1; y < Ny; y++)
            {
                for (i64 z = 1; z < Nz; z++)
                {
                    data[x][y][z] += data[x - 1][y][z] + data[x][y - 1][z] + data[x][y][z - 1] - data[x - 1][y - 1][z] - data[x - 1][y][z - 1] - data[x][y - 1][z - 1] + data[x - 1][y - 1][z - 1];
                }
            }
        }
    }

    //[0,x]×[0,y]×[0,z](閉区間直積)の累積和を得る
    //build後のみ
    T cumu(i64 x, i64 y, i64 z) {
        x++; y++; z++;
        return data[x][y][z];
    }

    //Quick用
    //[lx,rx]×[ly,ry]×[lz,rz](閉区間直積)の累積和を得る
    //build後のみ
    T cumu(i64 lx, i64 rx, i64 ly, i64 ry, i64 lz, i64 rz) {
        return cumu(rx, ry, rz)
            - cumu(lx - 1, ry, rz) - cumu(rx, ly - 1, rz) - cumu(rx, ry, lz - 1)
            + cumu(lx - 1, ly - 1, rz) + cumu(lx - 1, ry, lz-1) + cumu(rx,ly-1,lz-1)
            - cumu(lx-1,ly-1,lz-1);
    }
};