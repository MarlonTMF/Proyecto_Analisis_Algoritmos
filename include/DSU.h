#ifndef DSU_H
#define DSU_H

#include <vector>
#include <unordered_set>
#include <numeric>

using namespace std;

class DSU {
private:
    vector<int> parent_;
    vector<int> rank_;

public:
    explicit DSU(int n) : parent_(n), rank_(n, 0) {
        iota(parent_.begin(), parent_.end(), 0); // parent[i] = i
    }

    int find(int i) {
        if (parent_[i] != i)
            parent_[i] = find(parent_[i]); // path compression
        return parent_[i];
    }

    bool unite(int i, int j) {
        int ri = find(i), rj = find(j);
        if (ri == rj) return false;
        if (rank_[ri] < rank_[rj]) swap(ri, rj);
        parent_[rj] = ri;
        if (rank_[ri] == rank_[rj]) rank_[ri]++;
        return true;
    }

    int countRoots(int n) {
        unordered_set<int> roots;
        for (int i = 0; i < n; ++i)
            roots.insert(find(i));
        return static_cast<int>(roots.size());
    }
};

#endif // DSU_H
