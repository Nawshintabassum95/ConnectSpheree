#ifndef STRUCTURES_HPP
#define STRUCTURES_HPP

#include <iostream>
#include <string>
using namespace std;
// 1. DYNAMIC ARRAY (manual resizable array)
template <typename T>
class DynamicArray {
private:
    T* data;
    int capacity;
    int count;

    void resize(int newCapacity) {
        T* newData = new T[newCapacity];
        for (int i = 0; i < count; i++) newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    DynamicArray(int initialCapacity = 4) {
        capacity = initialCapacity;
        count = 0;
        data = new T[capacity];
    }

    ~DynamicArray() { delete[] data; }

    // Deep copy constructor & assignment (needed since we manage raw memory)
    DynamicArray(const DynamicArray& other) {
        capacity = other.capacity;
        count = other.count;
        data = new T[capacity];
        for (int i = 0; i < count; i++) data[i] = other.data[i];
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this;
        delete[] data;
        capacity = other.capacity;
        count = other.count;
        data = new T[capacity];
        for (int i = 0; i < count; i++) data[i] = other.data[i];
        return *this;
    }

    void push_back(const T& item) {
        if (count == capacity) resize(capacity * 2);
        data[count++] = item;
    }

    void removeAt(int index) {
        if (index < 0 || index >= count) return;
        for (int i = index; i < count - 1; i++) data[i] = data[i + 1];
        count--;
    }

    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }

    int size() const { return count; }
    bool empty() const { return count == 0; }

    void clear() { count = 0; }
};

// 2. STACK (array-based, manual)
template <typename T>
class Stack {
private:
    DynamicArray<T> arr;

public:
    void push(const T& item) { arr.push_back(item); }

    void pop() {
        if (!arr.empty()) arr.removeAt(arr.size() - 1);
    }

    T& top() { return arr[arr.size() - 1]; }

    bool empty() const { return arr.empty(); }

    int size() const { return arr.size(); }
};

// 3. QUEUE (circular array-based, manual)
template <typename T>
class Queue {
private:
    T* data;
    int capacity;
    int frontIdx, rearIdx, count;

    void resize(int newCapacity) {
        T* newData = new T[newCapacity];
        for (int i = 0; i < count; i++)
            newData[i] = data[(frontIdx + i) % capacity];
        delete[] data;
        data = newData;
        capacity = newCapacity;
        frontIdx = 0;
        rearIdx = count;
    }

public:
    Queue(int initialCapacity = 8) {
        capacity = initialCapacity;
        data = new T[capacity];
        frontIdx = 0;
        rearIdx = 0;
        count = 0;
    }

    ~Queue() { delete[] data; }

    void enqueue(const T& item) {
        if (count == capacity) resize(capacity * 2);
        data[rearIdx] = item;
        rearIdx = (rearIdx + 1) % capacity;
        count++;
    }

    void dequeue() {
        if (count == 0) return;
        frontIdx = (frontIdx + 1) % capacity;
        count--;
    }

    T& front() { return data[frontIdx]; }

    bool empty() const { return count == 0; }

    int size() const { return count; }
};

// 4. DOUBLY LINKED LIST (manual)
//    Used for: per-user post history & activity feed (needs forward
//    and backward traversal, frequent insert/delete at both ends).

template <typename T>
struct DLLNode {
    T data;
    DLLNode* prev;
    DLLNode* next;
    DLLNode(const T& val) : data(val), prev(nullptr), next(nullptr) {}
};

template <typename T>
class DoublyLinkedList {
private:
    DLLNode<T>* head;
    DLLNode<T>* tail;
    int count;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~DoublyLinkedList() {
        DLLNode<T>* curr = head;
        while (curr) {
            DLLNode<T>* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
    }

    // Deep copy
    DoublyLinkedList(const DoublyLinkedList& other) : head(nullptr), tail(nullptr), count(0) {
        DLLNode<T>* curr = other.head;
        while (curr) {
            pushBack(curr->data);
            curr = curr->next;
        }
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this == &other) return *this;
        DLLNode<T>* curr = head;
        while (curr) { DLLNode<T>* nxt = curr->next; delete curr; curr = nxt; }
        head = tail = nullptr;
        count = 0;
        curr = other.head;
        while (curr) { pushBack(curr->data); curr = curr->next; }
        return *this;
    }

    void pushFront(const T& val) {
        DLLNode<T>* node = new DLLNode<T>(val);
        if (!head) { head = tail = node; }
        else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        count++;
    }

    void pushBack(const T& val) {
        DLLNode<T>* node = new DLLNode<T>(val);
        if (!tail) { head = tail = node; }
        else {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
        count++;
    }

    DLLNode<T>* getHead() const { return head; }
    DLLNode<T>* getTail() const { return tail; }
    int size() const { return count; }
    bool empty() const { return count == 0; }
};

#endif // STRUCTURES_HPP
