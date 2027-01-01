#include <iostream>
#include <chrono>
#include <vector>
#include <utility>
#include <map>
#include <random>

#define private public
#include "Surf.h"
#undef private

using namespace std;
using namespace chrono;

// ---------- 树高（迭代，避免退化链递归过深） ----------
static int bstHeight(BS_Tree<int>::node* root) {
    if (root == nullptr) return 0;
    int best = 0;
    vector<pair<BS_Tree<int>::node*, int>> st;
    st.push_back({ root, 1 });
    while (!st.empty()) {
        pair<BS_Tree<int>::node*, int> cur = st.back();
        st.pop_back();
        if (cur.second > best) best = cur.second;
        if (cur.first->left) st.push_back({ cur.first->left, cur.second + 1 });
        if (cur.first->right) st.push_back({ cur.first->right, cur.second + 1 });
    }
    return best;
}

static int rbHeight(RB_Tree<int>::node* root, RB_Tree<int>::node* nil) {
    if (root == nil) return 0;
    int best = 0;
    vector<pair<RB_Tree<int>::node*, int>> st;
    st.push_back({ root, 1 });
    while (!st.empty()) {
        pair<RB_Tree<int>::node*, int> cur = st.back();
        st.pop_back();
        if (cur.second > best) best = cur.second;
        if (cur.first->left != nil) st.push_back({ cur.first->left, cur.second + 1 });
        if (cur.first->right != nil) st.push_back({ cur.first->right, cur.second + 1 });
    }
    return best;
}

// ---------- 查找某 key 需访问的节点数（与 Surf.h 的查找逻辑一致） ----------
static int bstSearchSteps(BS_Tree<int>::node* root, int key) {
    int steps = 0;
    BS_Tree<int>::node* cur = root;
    while (cur != nullptr && cur->key != key) {
        ++steps;
        cur = (key > cur->key) ? cur->right : cur->left;
    }
    if (cur != nullptr) ++steps;
    return steps;
}

static int rbSearchSteps(RB_Tree<int>::node* root, RB_Tree<int>::node* nil, int key) {
    int steps = 0;
    RB_Tree<int>::node* cur = root;
    while (cur != nil && cur->key != key) {
        ++steps;
        cur = (key > cur->key) ? cur->right : cur->left;
    }
    if (cur != nil) ++steps;
    return steps;
}

// ---------- 红黑树不变量检查（随机对拍用） ----------
static int rbCheckBH(RB_Tree<int>::node* n, RB_Tree<int>::node* nil) {
    if (n == nil) return 1;
    if (n->color == RB_Tree<int>::Red) {
        if ((n->left != nil && n->left->color == RB_Tree<int>::Red) ||
            (n->right != nil && n->right->color == RB_Tree<int>::Red)) return -1;
    }
    int l = rbCheckBH(n->left, nil);
    int r = rbCheckBH(n->right, nil);
    if (l < 0 || r < 0 || l != r) return -1;
    return l + (n->color == RB_Tree<int>::Black ? 1 : 0);
}

static bool rbValid(RB_Tree<int>& t) {
    if (t.nil == nullptr) return false;
    if (t.nil->color != RB_Tree<int>::Black) return false;
    if (t.nil->left != t.nil || t.nil->right != t.nil) return false;
    if (t.root == t.nil) return true;
    if (t.root->p != t.nil) return false;
    if (t.root->color != RB_Tree<int>::Black) return false;
    return rbCheckBH(t.root, t.nil) > 0;
}

// ---------- 随机对拍 ----------
// 1) RB_Tree（唯一 key）vs std::map
static bool diffRBvsMap() {
    for (int seed = 1; seed <= 20; ++seed) {
        RB_Tree<int> rb;
        map<int, int> mp;
        mt19937 rng(seed);
        for (int step = 0; step < 2000; ++step) {
            int k = (int)(rng() % 1000) + 1;
            int op = (int)(rng() % 3);
            if (op == 0) {
                if (mp.find(k) == mp.end()) {   // 唯一 key：已存在则跳过（RB_Tree 插入不更新）
                    rb.insert(k, k * 10);
                    mp[k] = k * 10;
                }
            } else if (op == 1) {
                bool got = rb.remove(k);
                bool exp = mp.erase(k) > 0;
                if (got != exp) return false;
            } else {
                int got = rb.search(k);
                map<int, int>::iterator it = mp.find(k);
                int exp = (it == mp.end()) ? 0 : it->second;
                if (got != exp) return false;
            }
            if (step % 50 == 0 && !rbValid(rb)) return false;
        }
        if (!rbValid(rb)) return false;
    }
    return true;
}

// 2) RB_Tree（允许重复 key）vs 计数表（map<key, count>）
static bool diffRBvsDup() {
    for (int seed = 1; seed <= 20; ++seed) {
        RB_Tree<int> rb;
        map<int, int> cnt;   // key -> 出现次数
        mt19937 rng(seed + 1000);
        for (int step = 0; step < 2000; ++step) {
            int k = (int)(rng() % 50) + 1;
            int op = (int)(rng() % 3);
            if (op == 0) {
                rb.insert(k, k * 10);
                cnt[k]++;
            } else if (op == 1) {
                bool got = rb.remove(k);
                map<int, int>::iterator it = cnt.find(k);
                bool exp = (it != cnt.end() && it->second > 0);
                if (got != exp) return false;
                if (exp) {
                    if (--it->second == 0) cnt.erase(it);
                }
            } else {
                int got = rb.search(k);
                map<int, int>::iterator it = cnt.find(k);
                int exp = (it != cnt.end() && it->second > 0) ? k * 10 : 0;
                if (got != exp) return false;
            }
            if (step % 50 == 0 && !rbValid(rb)) return false;
        }
        if (!rbValid(rb)) return false;
    }
    return true;
}

// 3) BS_Tree（同 key 更新值）vs std::map
static bool diffBSvsMap() {
    for (int seed = 1; seed <= 20; ++seed) {
        BS_Tree<int> bst;
        map<int, int> mp;
        mt19937 rng(seed + 2000);
        for (int step = 0; step < 2000; ++step) {
            int k = (int)(rng() % 1000) + 1;
            int op = (int)(rng() % 3);
            int v = (int)(rng() % 100000) + 1;   // 非 0（未找到返回 T{} = 0）
            if (op == 0) {
                bst.insert(k, v);   // BS_Tree：同 key 覆盖更新
                mp[k] = v;
            } else if (op == 1) {
                bool got = bst.remove(k);
                bool exp = mp.erase(k) > 0;
                if (got != exp) return false;
            } else {
                int got = bst.search(k);
                map<int, int>::iterator it = mp.find(k);
                int exp = (it == mp.end()) ? 0 : it->second;
                if (got != exp) return false;
            }
        }
    }
    return true;
}

int main() {
    const int N_BST = 5000;    // BST 最坏情况规模（再大 O(N^2) 会慢到像卡死）
    const int N_RB  = 50000;   // RB 用更大规模，仍然很快

    cout << "========== BST 最坏情况 vs RBT 对比 ==========" << endl;
    cout << "BS_Tree : N = " << N_BST << "（升序插入 1.." << N_BST << "，最坏情况：退化成单链）" << endl;
    cout << "RB_Tree : N = " << N_RB << "（升序插入 1.." << N_RB << "，红黑树自平衡）" << endl;
    cout << endl;

    // ---------- BS_Tree ----------
    BS_Tree<int> bst;
    auto b0 = steady_clock::now();
    for (int i = 1; i <= N_BST; ++i) bst.insert(i, i);
    auto b1 = steady_clock::now();

    int hBst = bstHeight(bst.root);
    int sBstMax = bstSearchSteps(bst.root, N_BST);

    volatile long long sink = 0;
    auto b2 = steady_clock::now();
    for (int i = 1; i <= N_BST; ++i) sink += bst.search(i);
    auto b3 = steady_clock::now();

    auto b4 = steady_clock::now();
    for (int i = N_BST; i >= 1; --i) bst.remove(i);
    auto b5 = steady_clock::now();

    // ---------- RB_Tree ----------
    RB_Tree<int> rbt;
    auto r0 = steady_clock::now();
    for (int i = 1; i <= N_RB; ++i) rbt.insert(i, i);
    auto r1 = steady_clock::now();

    int hRb = rbHeight(rbt.root, rbt.nil);
    int sRbMax = rbSearchSteps(rbt.root, rbt.nil, N_RB);

    auto r2 = steady_clock::now();
    for (int i = 1; i <= N_RB; ++i) sink += rbt.search(i);
    auto r3 = steady_clock::now();

    auto r4 = steady_clock::now();
    for (int i = N_RB; i >= 1; --i) rbt.remove(i);
    auto r5 = steady_clock::now();

    // ---------- 输出 ----------
    auto us = [](steady_clock::time_point a, steady_clock::time_point b) -> long long {
        return (long long)duration_cast<microseconds>(b - a).count();
    };

    cout << "[1] 树高" << endl;
    cout << "  BS_Tree (N=" << N_BST << ") : " << hBst << "   （退化成单链）" << endl;
    cout << "  RB_Tree (N=" << N_RB << ") : " << hRb << "   （红黑树保证 O(log N)）" << endl;
    cout << endl;

    cout << "[2] 查找最大值访问的节点数（比较次数）" << endl;
    cout << "  BS_Tree (key=" << N_BST << ")  : " << sBstMax << endl;
    cout << "  RB_Tree (key=" << N_RB << ") : " << sRbMax << endl;
    cout << endl;

    cout << "[3] 耗时（单位：微秒 us）" << endl;
    cout << "  BS_Tree (N=" << N_BST << ") : 插入 " << us(b0, b1)
         << "   查找 " << us(b2, b3) << "   删除(倒序) " << us(b4, b5) << endl;
    cout << "  RB_Tree (N=" << N_RB << ") : 插入 " << us(r0, r1)
         << "   查找 " << us(r2, r3) << "   删除(倒序) " << us(r4, r5) << endl;
    cout << endl;

    cout << "[4] 单次操作平均耗时（us / 次）" << endl;
    cout << "  BS_Tree : 插入 " << (double)us(b0, b1) / N_BST
         << "   查找 " << (double)us(b2, b3) / N_BST
         << "   删除 " << (double)us(b4, b5) / N_BST << endl;
    cout << "  RB_Tree : 插入 " << (double)us(r0, r1) / N_RB
         << "   查找 " << (double)us(r2, r3) / N_RB
         << "   删除 " << (double)us(r4, r5) / N_RB << endl;
    cout << endl;

    cout << "校验和: " << (long long)sink << endl;
    cout << "结论：" << endl;
    cout << "  BS_Tree 在有序数据下退化为单链：树高 O(N)，单次操作 O(N)。" << endl;
    cout << "  RB_Tree 通过旋转 + 变色保持平衡：树高 O(log N)，单次操作 O(log N)，规模大 10 倍仍很快。" << endl;

    // ---------- 随机对拍（与 STL 对照） ----------
    bool ok1 = diffRBvsMap();
    bool ok2 = diffRBvsDup();
    bool ok3 = diffBSvsMap();
    cout << endl;
    cout << "[5] 随机对拍（每项 20 seeds x 2000 ops）" << endl;
    cout << "  RB_Tree vs std::map（唯一 key）   : " << (ok1 ? "PASS" : "FAIL") << endl;
    cout << "  RB_Tree vs 计数表（允许重复 key） : " << (ok2 ? "PASS" : "FAIL") << endl;
    cout << "  BS_Tree vs std::map（更新语义）   : " << (ok3 ? "PASS" : "FAIL") << endl;
    if (!ok1 || !ok2 || !ok3) return 1;
    return 0;
}
