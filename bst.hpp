#ifndef BST_HPP
#define BST_HPP

#include "structures.hpp"

// BINARY SEARCH TREE (manual)
// Used for:
//  1) Storing Users indexed by integer userID -> ordered traversal,
//     range queries, fast lookup (O(log n) average).
//  2) Comment threads: each comment's replies kept in a BST ordered
//     by timestamp so they can be displayed in chronological order
//     via in-order traversal, while insertion stays O(log n) average.


template <typename K, typename V>
struct BSTNode {
    K key;
    V value;
    BSTNode* left;
    BSTNode* right;
    BSTNode(const K& k, const V& v) : key(k), value(v), left(nullptr), right(nullptr) {}
};

template <typename K, typename V>
class BST {
private:
    BSTNode<K, V>* root;
    int count;

    BSTNode<K, V>* insertNode(BSTNode<K, V>* node, const K& key, const V& value) {
        if (!node) { count++; return new BSTNode<K, V>(key, value); }
        if (key < node->key) node->left = insertNode(node->left, key, value);
        else if (key > node->key) node->right = insertNode(node->right, key, value);
        else node->value = value; // update existing
        return node;
    }

    BSTNode<K, V>* findNode(BSTNode<K, V>* node, const K& key) const {
        if (!node) return nullptr;
        if (key == node->key) return node;
        if (key < node->key) return findNode(node->left, key);
        return findNode(node->right, key);
    }

    BSTNode<K, V>* findMin(BSTNode<K, V>* node) const {
        while (node && node->left) node = node->left;
        return node;
    }

    BSTNode<K, V>* removeNode(BSTNode<K, V>* node, const K& key) {
        if (!node) return nullptr;
        if (key < node->key) node->left = removeNode(node->left, key);
        else if (key > node->key) node->right = removeNode(node->right, key);
        else {
            if (!node->left) {
                BSTNode<K, V>* temp = node->right;
                delete node;
                count--;
                return temp;
            } else if (!node->right) {
                BSTNode<K, V>* temp = node->left;
                delete node;
                count--;
                return temp;
            } else {
                BSTNode<K, V>* successor = findMin(node->right);
                node->key = successor->key;
                node->value = successor->value;
                node->right = removeNode(node->right, successor->key);
            }
        }
        return node;
    }

    void inorderCollect(BSTNode<K, V>* node, DynamicArray<V>& out) const {
        if (!node) return;
        inorderCollect(node->left, out);
        out.push_back(node->value);
        inorderCollect(node->right, out);
    }

    void destroy(BSTNode<K, V>* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    BSTNode<K, V>* copyTree(BSTNode<K, V>* node) {
        if (!node) return nullptr;
        BSTNode<K, V>* newNode = new BSTNode<K, V>(node->key, node->value);
        newNode->left = copyTree(node->left);
        newNode->right = copyTree(node->right);
        return newNode;
    }

public:
    BST() : root(nullptr), count(0) {}
    ~BST() { destroy(root); }

    BST(const BST& other) : root(nullptr), count(other.count) {
        root = const_cast<BST&>(other).copyTree(other.root);
    }

    BST& operator=(const BST& other) {
        if (this == &other) return *this;
        destroy(root);
        count = other.count;
        root = const_cast<BST&>(other).copyTree(other.root);
        return *this;
    }

    void insert(const K& key, const V& value) {
        root = insertNode(root, key, value);
    }

    bool find(const K& key, V& out) const {
        BSTNode<K, V>* node = findNode(root, key);
        if (!node) return false;
        out = node->value;
        return true;
    }

    bool contains(const K& key) const {
        return findNode(root, key) != nullptr;
    }

    void remove(const K& key) {
        root = removeNode(root, key);
    }

    // In-order traversal returns values sorted by key
    DynamicArray<V> inorder() const {
        DynamicArray<V> out;
        inorderCollect(root, out);
        return out;
    }

    int size() const { return count; }
    bool empty() const { return count == 0; }
};

#endif // BST_HPP
*
