#pragma once
#include <iostream>
#include <vector>
#include <string>

struct FileMeta {
    std::string name;
    int inode;
    std::string location;
};

class BTreeNode {
public:
    bool leaf;
    int t; // 最小次数
    std::vector<FileMeta> keys;
    std::vector<BTreeNode*> children;

    BTreeNode(int _t, bool _leaf);
    void traverse();
    BTreeNode* search(const std::string &name);
    void insertNonFull(const FileMeta &k);
    void splitChild(int i, BTreeNode *y);
};

class BTree {
public:
    BTreeNode *root;
    int t; // 最小次数

    BTree(int _t) {
        root = nullptr;
        t = _t;
    }

    void traverse() {
        if (root) root->traverse();
    }

    BTreeNode* search(const std::string &name) {
        return root ? root->search(name) : nullptr;
    }

    void insert(const FileMeta &k);
};
