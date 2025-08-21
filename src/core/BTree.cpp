#include "BTree.h"

// ----- BTreeNode -----
BTreeNode::BTreeNode(int _t, bool _leaf) {
    t = _t;
    leaf = _leaf;
}

// 中順走査
void BTreeNode::traverse() {
    int i;
    for (i = 0; i < keys.size(); i++) {
        if (!leaf)
            children[i]->traverse();
        std::cout << keys[i].name << " (" << keys[i].inode << ")\n";
    }
    if (!leaf)
        children[i]->traverse();
}

// キー検索
BTreeNode* BTreeNode::search(const std::string &name) {
    int i = 0;
    while (i < keys.size() && name > keys[i].name)
        i++;

    if (i < keys.size() && keys[i].name == name)
        return this;

    if (leaf)
        return nullptr;

    return children[i]->search(name);
}

// 非満ノードへの挿入
void BTreeNode::insertNonFull(const FileMeta &k) {
    int i = keys.size() - 1;

    if (leaf) {
        keys.push_back(k);
        while (i >= 0 && keys[i].name > k.name) {
            keys[i+1] = keys[i];
            i--;
        }
        keys[i+1] = k;
    } else {
        while (i >= 0 && keys[i].name > k.name)
            i--;
        i++;
        if (children[i]->keys.size() == 2*t-1) {
            splitChild(i, children[i]);
            if (keys[i].name < k.name)
                i++;
        }
        children[i]->insertNonFull(k);
    }
}

// 子ノード分割
void BTreeNode::splitChild(int i, BTreeNode *y) {
    BTreeNode *z = new BTreeNode(y->t, y->leaf);
    for (int j = 0; j < t-1; j++)
        z->keys.push_back(y->keys[j+t]);

    if (!y->leaf) {
        for (int j = 0; j < t; j++)
            z->children.push_back(y->children[j+t]);
    }

    y->keys.resize(t-1);
    if (!y->leaf)
        y->children.resize(t);

    children.insert(children.begin() + i + 1, z);
    keys.insert(keys.begin() + i, y->keys[t-1]);
}

// ----- BTree -----
void BTree::insert(const FileMeta &k) {
    if (!root) {
        root = new BTreeNode(t, true);
        root->keys.push_back(k);
    } else {
        if (root->keys.size() == 2*t - 1) {
            BTreeNode *s = new BTreeNode(t, false);
            s->children.push_back(root);
            s->splitChild(0, root);
            int i = 0;
            if (s->keys[0].name < k.name)
                i++;
            s->children[i]->insertNonFull(k);
            root = s;
        } else {
            root->insertNonFull(k);
        }
    }
}