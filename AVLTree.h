#ifndef AVLTREE_H
#define AVLTREE_H

#include "LinkedList.h"

template <class T>
struct TreeNode {
    T            data;
    TreeNode<T>* left;
    TreeNode<T>* right;
    int          height;

    explicit TreeNode(const T& value)
        : data(value), left(nullptr), right(nullptr), height(1) {}
};

template <class T>
class BST {
protected:
    TreeNode<T>* root;
    int          count;
    virtual TreeNode<T>* insertNode(TreeNode<T>* node, const T& value, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new TreeNode<T>(value);
        }
        if (value < node->data) {
            node->left = insertNode(node->left, value, inserted);
        } else if (node->data < value) {
            node->right = insertNode(node->right, value, inserted);
        } else {
            inserted = false;
        }
        return node;
    }

    virtual TreeNode<T>* removeNode(TreeNode<T>* node, const T& value, bool& removed) {
        if (node == nullptr) {
            removed = false;
            return nullptr;
        }
        if (value < node->data) {
            node->left = removeNode(node->left, value, removed);
        } else if (node->data < value) {
            node->right = removeNode(node->right, value, removed);
        } else {
            removed = true;
            if (node->left == nullptr) {
                TreeNode<T>* r = node->right;
                delete node;
                return r;
            }
            if (node->right == nullptr) {
                TreeNode<T>* l = node->left;
                delete node;
                return l;
            }
            TreeNode<T>* succ = minNode(node->right);
            node->data = succ->data;
            bool ignored = false;
            node->right = removeNode(node->right, node->data, ignored);
        }
        return node;
    }

    static TreeNode<T>* minNode(TreeNode<T>* node) {
        while (node->left != nullptr) node = node->left;
        return node;
    }

    static int nodeHeight(const TreeNode<T>* node) {
        return node == nullptr ? 0 : node->height;
    }

    static int heightOf(const TreeNode<T>* node) {
        if (node == nullptr) return 0;
        int l = heightOf(node->left);
        int r = heightOf(node->right);
        return 1 + (l > r ? l : r);
    }

    static void inorderCollect(TreeNode<T>* node, LinkedList<T>& out) {
        if (node == nullptr) return;
        inorderCollect(node->left, out);
        out.append(node->data);
        inorderCollect(node->right, out);
    }

    static void destroy(TreeNode<T>* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

public:
    BST() : root(nullptr), count(0) {}
    virtual ~BST() { destroy(root); }

    bool insert(const T& value) {
        bool inserted = false;
        root = insertNode(root, value, inserted);
        if (inserted) ++count;
        return inserted;
    }

    bool remove(const T& value) {
        bool removed = false;
        root = removeNode(root, value, removed);
        if (removed) --count;
        return removed;
    }

    T* search(const T& value) {
        TreeNode<T>* cur = root;
        while (cur != nullptr) {
            if (value < cur->data)      cur = cur->left;
            else if (cur->data < value) cur = cur->right;
            else                        return &cur->data;
        }
        return nullptr;
    }


    void inorder(LinkedList<T>& out) {
        inorderCollect(root, out);
    }

    void clear() {
        destroy(root);
        root  = nullptr;
        count = 0;
    }

    int  size()    const { return count; }
    bool isEmpty() const { return count == 0; }

    int getHeight() const { return heightOf(root); }
};

template <class T>
class AVLTree : public BST<T> {
private:
    typedef TreeNode<T> Node_;

    void updateHeight(Node_* n) {
        int l = BST<T>::nodeHeight(n->left);
        int r = BST<T>::nodeHeight(n->right);
        n->height = 1 + (l > r ? l : r);
    }

    int balanceFactor(Node_* n) const {
        return n == nullptr ? 0
        : BST<T>::nodeHeight(n->left) - BST<T>::nodeHeight(n->right);
    }

    Node_* rotateRight(Node_* y) {
        Node_* x = y->left;
        Node_* b = x->right;
        x->right = y;
        y->left  = b;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    Node_* rotateLeft(Node_* x) {
        Node_* y = x->right;
        Node_* b = y->left;
        y->left  = x;
        x->right = b;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    Node_* rebalance(Node_* n) {
        if (n == nullptr) return nullptr;
        updateHeight(n);
        int bf = balanceFactor(n);

        if (bf > 1) {
            if (balanceFactor(n->left) < 0)
                n->left = rotateLeft(n->left);
            return rotateRight(n);
        }
        if (bf < -1) {
            if (balanceFactor(n->right) > 0)
                n->right = rotateRight(n->right);
            return rotateLeft(n);
        }
        return n;
    }
    Node_* insertNode(Node_* node, const T& value, bool& inserted) override {
        node = BST<T>::insertNode(node, value, inserted);
        return rebalance(node);
    }

    Node_* removeNode(Node_* node, const T& value, bool& removed) override {
        node = BST<T>::removeNode(node, value, removed);
        return rebalance(node);
    }

    bool checkBalanced(Node_* n, int& h) const {
        if (n == nullptr) { h = 0; return true; }
        int lh = 0, rh = 0;
        if (!checkBalanced(n->left, lh) || !checkBalanced(n->right, rh)) return false;
        int diff = lh > rh ? lh - rh : rh - lh;
        if (diff > 1) return false;
        h = 1 + (lh > rh ? lh : rh);
        return n->height == h;
    }

public:
    AVLTree() : BST<T>() {}

    bool isBalanced() const {
        int h = 0;
        return checkBalanced(BST<T>::root, h);
    }
};

#endif
