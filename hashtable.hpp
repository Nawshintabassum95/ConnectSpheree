#ifndef HASHTABLE_HPP
#define HASHTABLE_HPP

#include "structures.hpp"
#include <string>
using namespace std;

// HASH TABLE (manual, separate chaining via singly linked list buckets)
// Used for: fast O(1) average lookup of User by username -> userID


template <typename K, typename V>
struct HashNode {
    K key;
    V value;
    HashNode* next;
    HashNode(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
};

template <typename K, typename V>
class HashTable {
private:
    HashNode<K, V>** buckets;
    int capacity;
    int count;

    // djb2-style string hash
    unsigned long hashFunc(const string& key) const {
        unsigned long hash = 5381;
        for (size_t i = 0; i < key.size(); i++) {
            hash = ((hash << 5) + hash) + (unsigned char)key[i];
        }
        return hash;
    }

    int indexFor(const K& key) const {
        return (int)(hashFunc(key) % (unsigned long)capacity);
    }

    void rehash() {
        int oldCapacity = capacity;
        HashNode<K, V>** oldBuckets = buckets;

        capacity *= 2;
        buckets = new HashNode<K, V>*[capacity];
        for (int i = 0; i < capacity; i++) buckets[i] = nullptr;

        for (int i = 0; i < oldCapacity; i++) {
            HashNode<K, V>* curr = oldBuckets[i];
            while (curr) {
                HashNode<K, V>* nxt = curr->next;
                int idx = indexFor(curr->key);
                curr->next = buckets[idx];
                buckets[idx] = curr;
                curr = nxt;
            }
        }
        delete[] oldBuckets;
    }

public:
    HashTable(int initialCapacity = 16) {
        capacity = initialCapacity;
        count = 0;
        buckets = new HashNode<K, V>*[capacity];
        for (int i = 0; i < capacity; i++) buckets[i] = nullptr;
    }

    ~HashTable() {
        for (int i = 0; i < capacity; i++) {
            HashNode<K, V>* curr = buckets[i];
            while (curr) {
                HashNode<K, V>* nxt = curr->next;
                delete curr;
                curr = nxt;
            }
        }
        delete[] buckets;
    }

    void insert(const K& key, const V& value) {
        if ((double)count / capacity > 0.75) rehash();

        int idx = indexFor(key);
        HashNode<K, V>* curr = buckets[idx];
        while (curr) {
            if (curr->key == key) { curr->value = value; return; } // update
            curr = curr->next;
        }
        HashNode<K, V>* node = new HashNode<K, V>(key, value);
        node->next = buckets[idx];
        buckets[idx] = node;
        count++;
    }

    // Returns true if found, sets out to the value
    bool find(const K& key, V& out) const {
        int idx = indexFor(key);
        HashNode<K, V>* curr = buckets[idx];
        while (curr) {
            if (curr->key == key) { out = curr->value; return true; }
            curr = curr->next;
        }
        return false;
    }

    bool contains(const K& key) const {
        V dummy;
        return find(key, dummy);
    }

    void remove(const K& key) {
        int idx = indexFor(key);
        HashNode<K, V>* curr = buckets[idx];
        HashNode<K, V>* prev = nullptr;
        while (curr) {
            if (curr->key == key) {
                if (prev) prev->next = curr->next;
                else buckets[idx] = curr->next;
                delete curr;
                count--;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    int size() const { return count; }
};

#endif // HASHTABLE_HPP
