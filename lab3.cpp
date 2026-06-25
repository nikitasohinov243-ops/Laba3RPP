#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <limits>
#include <ctime>
#include <cstdlib>
using namespace std;

template <typename T>
struct SumOp {
    T operator()(T a, T b) const { return a + b; }
    T neutral() const { return T(0); }
};

template <typename T>
struct MinOp {
    T operator()(T a, T b) const { return min(a, b); }
    T neutral() const { return numeric_limits<T>::max(); }
};

template <typename T, typename Op>
class SqrtDecomp {
    int n, blockSize, numBlocks;
    vector<T> arr;
    vector<T> blockAgg;
    Op op;
    T neutral;

public:
    SqrtDecomp(const vector<T>& data, Op _op, T _neutral)
        : n(data.size()), op(_op), neutral(_neutral) {
        blockSize = max(1, (int)sqrt(n) + 1);
        numBlocks = (n + blockSize - 1) / blockSize;
        arr = data;
        blockAgg.assign(numBlocks, neutral);
    }

    // Построение (заполнение агрегатов блоков)
    void build(long long& ops) {
        for (int b = 0; b < numBlocks; ++b) {
            T agg = neutral;
            int start = b * blockSize;
            int end = min(n, start + blockSize);
            for (int i = start; i < end; ++i) {
                agg = op(agg, arr[i]);
                ++ops;
            }
            blockAgg[b] = agg;
        }
    }

    // Запрос на полуинтервале [l, r)
    T query(int l, int r, long long& ops) {
        T res = neutral;
        int bL = l / blockSize;
        int bR = (r - 1) / blockSize;

        if (bL == bR) {
            for (int i = l; i < r; ++i) {
                res = op(res, arr[i]);
                ++ops;
            }
            return res;
        }

        int endLeft = min(n, (bL + 1) * blockSize);
        for (int i = l; i < endLeft; ++i) {
            res = op(res, arr[i]);
            ++ops;
        }

        for (int b = bL + 1; b < bR; ++b) {
            res = op(res, blockAgg[b]);
            ++ops;
        }

        int startRight = bR * blockSize;
        for (int i = startRight; i < r; ++i) {
            res = op(res, arr[i]);
            ++ops;
        }

        return res;
    }

    // Обновление в точке (пересчёт блока)
    void update(int pos, T val, long long& ops) {
        arr[pos] = val;
        int b = pos / blockSize;
        int start = b * blockSize;
        int end = min(n, start + blockSize);
        T agg = neutral;
        for (int i = start; i < end; ++i) {
            agg = op(agg, arr[i]);
            ++ops;
        }
        blockAgg[b] = agg;
    }
};

//  Дерево отрезков для RSQ
class SegTreeSum {
    int n, size;
    vector<int> tree;

public:
    SegTreeSum(const vector<int>& data) : n(data.size()) {
        size = 1;
        while (size < n) size <<= 1;
        tree.assign(2 * size, 0);
    }

    void build(const vector<int>& data, long long& ops) {
        for (int i = 0; i < n; ++i)
            tree[size + i] = data[i];
        for (int i = size - 1; i >= 1; --i) {
            tree[i] = tree[2 * i] + tree[2 * i + 1];
            ++ops;   // каждое сложение при построении
        }
    }

    int query(int l, int r, long long& ops) { // [l, r)
        l += size;
        r += size;
        int res = 0;
        while (l < r) {
            if (l & 1) {
                res += tree[l];
                ++ops;
                ++l;
            }
            if (r & 1) {
                --r;
                res += tree[r];
                ++ops;
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }

    void update(int pos, int val, long long& ops) {
        pos += size;
        tree[pos] = val;
        pos >>= 1;
        while (pos) {
            tree[pos] = tree[2 * pos] + tree[2 * pos + 1];
            ++ops;
            pos >>= 1;
        }
    }
};

//Генерация случайных данных и тестирование
vector<int> genRandomArray(int n) {
    vector<int> arr(n);
    for (int& x : arr) x = rand() % 100;
    return arr;
}

// Замер среднего числа операций на запрос
template <typename Structure>
double measureQuery(Structure& st, const vector<int>& arr, int queryCount, bool isSqrt) {
    long long totalOps = 0;
    int n = arr.size();
    for (int q = 0; q < queryCount; ++q) {
        int l = rand() % n;
        int r = rand() % n;
        if (l > r) swap(l, r);
        ++r; // полуинтервал [l, r+1)
        long long ops = 0;
        st.query(l, r, ops);
        totalOps += ops;
    }
    return (double)totalOps / queryCount;
}

template <typename Structure>
double measureUpdate(Structure& st, const vector<int>& arr, int updateCount) {
    long long totalOps = 0;
    int n = arr.size();
    for (int q = 0; q < updateCount; ++q) {
        int pos = rand() % n;
        int val = rand() % 100;
        long long ops = 0;
        st.update(pos, val, ops);
        totalOps += ops;
    }
    return (double)totalOps / updateCount;
}

int main() {
    srand(42);


    vector<int> sizes;
    for (int n = 16; n <= 200000; n *= 2)
        sizes.push_back(n);

    // CSV-заголовок
    cout << "n,"
         << "build_sqrt_sum,build_sqrt_min,"
         << "query_sqrt_sum,query_sqrt_min,"
         << "update_sqrt_sum,update_sqrt_min,"
         << "build_seg_sum,query_seg_sum,update_seg_sum\n";

    for (int n : sizes) {
        vector<int> data = genRandomArray(n);

        //Корневая декомпозиция (сумма)
        SumOp<int> sumOp;
        SqrtDecomp<int, SumOp<int>> sqrtSum(data, sumOp, sumOp.neutral());
        long long opsBuild = 0;
        sqrtSum.build(opsBuild);
        double querySqrtSum = measureQuery(sqrtSum, data, 1000, true);
        double updateSqrtSum = measureUpdate(sqrtSum, data, 1000);

        //Корневая декомпозиция (минимум)
        MinOp<int> minOp;
        SqrtDecomp<int, MinOp<int>> sqrtMin(data, minOp, minOp.neutral());
        opsBuild = 0;
        sqrtMin.build(opsBuild);
        double querySqrtMin = measureQuery(sqrtMin, data, 1000, true);
        double updateSqrtMin = measureUpdate(sqrtMin, data, 1000);

        // Дерево отрезков (сумма)
        SegTreeSum segTree(data);
        long long opsBuildSeg = 0;
        segTree.build(data, opsBuildSeg);
        double querySeg = measureQuery(segTree, data, 1000, false);
        double updateSeg = measureUpdate(segTree, data, 1000);

        // Вывод строки CSV
        cout << n << ","
             << opsBuild << "," << opsBuild << ","
             << querySqrtSum << "," << querySqrtMin << ","
             << updateSqrtSum << "," << updateSqrtMin << ","
             << opsBuildSeg << "," << querySeg << "," << updateSeg << "\n";
    }

    return 0;
}