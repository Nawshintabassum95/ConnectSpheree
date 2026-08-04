#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include "structures.hpp"

// SORTING ALGORITHMS (manual)

// ---- MERGE SORT ----
// Used for: sorting Posts by timestamp (stable, O(n log n), good for
// large feeds where stability and predictable performance matter).
template <typename T, typename Compare>
void mergeArrays(DynamicArray<T>& arr, int left, int mid, int right, Compare comp) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    T* L = new T[n1];
    T* R = new T[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (comp(L[i], R[j])) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

template <typename T, typename Compare>
void mergeSort(DynamicArray<T>& arr, int left, int right, Compare comp) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid, comp);
    mergeSort(arr, mid + 1, right, comp);
    mergeArrays(arr, left, mid, right, comp);
}

template <typename T, typename Compare>
void mergeSort(DynamicArray<T>& arr, Compare comp) {
    if (arr.size() > 1) mergeSort(arr, 0, arr.size() - 1, comp);
}

// ---- QUICK SORT ----
// Used for: sorting Users by influence score (in-place, average
// O(n log n), low overhead - good for ranking leaderboards on the fly).
template <typename T>
void swapElems(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

template <typename T, typename Compare>
int partition(DynamicArray<T>& arr, int low, int high, Compare comp) {
    T pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (comp(arr[j], pivot)) {
            i++;
            swapElems(arr[i], arr[j]);
        }
    }
    swapElems(arr[i + 1], arr[high]);
    return i + 1;
}

template <typename T, typename Compare>
void quickSort(DynamicArray<T>& arr, int low, int high, Compare comp) {
    if (low < high) {
        int pi = partition(arr, low, high, comp);
        quickSort(arr, low, pi - 1, comp);
        quickSort(arr, pi + 1, high, comp);
    }
}

template <typename T, typename Compare>
void quickSort(DynamicArray<T>& arr, Compare comp) {
    if (arr.size() > 1) quickSort(arr, 0, arr.size() - 1, comp);
}

// ---- INSERTION SORT ----
// Used for: sorting small recently-added post batches (efficient
// for nearly-sorted small arrays).
template <typename T, typename Compare>
void insertionSort(DynamicArray<T>& arr, Compare comp) {
    for (int i = 1; i < arr.size(); i++) {
        T key = arr[i];
        int j = i - 1;
        while (j >= 0 && comp(key, arr[j])) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// BINARY SEARCH (manual)
// Used for: finding a Post / User by ID in an array sorted by ID.
// Returns index, or -1 if not found.

template <typename T, typename KeyType, typename KeyExtractor>
int binarySearch(const DynamicArray<T>& arr, KeyType key, KeyExtractor getKey) {
    int low = 0, high = arr.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        KeyType midKey = getKey(arr[mid]);
        if (midKey == key) return mid;
        else if (midKey < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}


// HEAP (manual array-based binary heap; supports MAX and MIN via a comparator flag)
// Used for:
//  - MAX-HEAP: ranking trending posts & influential users
//  - MIN-HEAP: finding least-active users for cleanup suggestions

template <typename T, typename Compare>
class Heap {
private:
    DynamicArray<T> data;
    Compare comp; // comp(a,b) == true means 'a should be higher priority than b'

    void heapifyUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (comp(data[idx], data[parent])) {
                swapElems(data[idx], data[parent]);
                idx = parent;
            } else break;
        }
    }

    void heapifyDown(int idx) {
        int n = data.size();
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int best = idx;

            if (left < n && comp(data[left], data[best])) best = left;
            if (right < n && comp(data[right], data[best])) best = right;

            if (best != idx) {
                swapElems(data[idx], data[best]);
                idx = best;
            } else break;
        }
    }

public:
    Heap(Compare c) : comp(c) {}

    void push(const T& item) {
        data.push_back(item);
        heapifyUp(data.size() - 1);
    }

    void pop() {
        if (data.empty()) return;
        data[0] = data[data.size() - 1];
        data.removeAt(data.size() - 1);
        if (!data.empty()) heapifyDown(0);
    }

    T& top() { return data[0]; }

    bool empty() const { return data.empty(); }

    int size() const { return data.size(); }

    // Get a copy of all elements (for iteration/printing without destroying heap)
    DynamicArray<T> getAll() const { return data; }
};

#endif // ALGORITHMS_HPP
