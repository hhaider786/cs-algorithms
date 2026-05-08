/*
 * CS243: Data Structures and Algorithms — Lab 6: Heap and HeapSort
 * Information Technology University, Lahore | Fall 2022
 * Muhammad Haider Mustafa | BSCS19032
 *
 * Lab Q1 asked us to implement buildHeap two ways and compare statistics:
 *
 *  Method A — bottom-up sift-down (tail to root):
 *    Start from the last non-leaf, sift each element down to its correct
 *    position. Proven O(n) overall because lower nodes do less work.
 *
 *  Method B — top-down bubble-up (insert style, front to back):
 *    Treat each element as a new insert and bubble it up to the root.
 *    O(n log n) overall — equivalent to n insertions.
 *
 * Lab Q2: HeapSort = buildHeap (Method A) + repeated removeMax in-place → O(n log n)
 */

#include <iostream>
#include <algorithm>
using namespace std;

// ─── Statistics ───────────────────────────────────────────────────────────────

struct Stats { int comparisons = 0, swaps = 0; };

// ─── Method A: bottom-up sift-down ────────────────────────────────────────────

void siftDown(int arr[], int n, int i, Stats& s) {
    while (true) {
        int largest = i;
        int left    = 2 * i + 1;   // 0-indexed: left child = 2i+1
        int right   = 2 * i + 2;

        s.comparisons++;
        if (left < n && arr[left] > arr[largest])   largest = left;
        s.comparisons++;
        if (right < n && arr[right] > arr[largest])  largest = right;

        if (largest == i) break;
        swap(arr[i], arr[largest]);
        s.swaps++;
        i = largest;
    }
}

Stats buildHeapBottomUp(int arr[], int n) {
    Stats s;
    // Start from last non-leaf: (n/2 - 1) downto 0
    for (int i = n / 2 - 1; i >= 0; i--)
        siftDown(arr, n, i, s);
    return s;
}

// ─── Method B: top-down bubble-up ─────────────────────────────────────────────

Stats buildHeapTopDown(int arr[], int n) {
    Stats s;
    for (int i = 1; i < n; i++) {
        int j = i;
        while (j > 0) {
            int parent = (j - 1) / 2;
            s.comparisons++;
            if (arr[j] > arr[parent]) { swap(arr[j], arr[parent]); s.swaps++; j = parent; }
            else break;
        }
    }
    return s;
}

// ─── HeapSort (uses Method A) ─────────────────────────────────────────────────

void heapSort(int arr[], int n) {
    Stats dummy;
    // Phase 1: build max-heap
    for (int i = n / 2 - 1; i >= 0; i--)
        siftDown(arr, n, i, dummy);

    // Phase 2: repeatedly move max to end, shrink heap
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);           // put current max at sorted position
        siftDown(arr, i, 0, dummy);     // restore heap on reduced array
    }
}

// ─── UnorderedOptArray ────────────────────────────────────────────────────────
/*
 * Lab Q3: Optimised unordered array.
 *   Insert — O(1): append to end.
 *   Remove — O(1): overwrite target with last element, shrink (avoids shifting).
 *   Search — O(n): linear scan; on hit, swap with left neighbour (move-to-left
 *            heuristic so frequently accessed elements migrate toward the front).
 */

class UnorderedOptArray {
    static const int CAPACITY = 50;
    int data[CAPACITY];
    int size;
public:
    UnorderedOptArray() : size(0) {}

    void insert(int val) {
        if (size >= CAPACITY) return;
        data[size++] = val;
    }

    bool remove(int val) {
        for (int i = 0; i < size; i++) {
            if (data[i] == val) {
                data[i] = data[--size];   // fill gap with last element — O(1)
                return true;
            }
        }
        return false;
    }

    // Returns index or -1. Swaps found element with its left neighbour.
    int search(int val) {
        for (int i = 0; i < size; i++) {
            if (data[i] == val) {
                if (i > 0) swap(data[i], data[i - 1]);  // move-to-left
                return i > 0 ? i - 1 : 0;
            }
        }
        return -1;
    }

    void print() const {
        for (int i = 0; i < size; i++) cout << data[i] << " ";
        cout << "\n";
    }
};

// ─── Driver ───────────────────────────────────────────────────────────────────

int main() {
    int arrA[] = {12, 11, 13, 5, 6, 7, 3, 8, 9, 2, 4, 15, 1, 10, 14, 16};
    int arrB[16];
    int n = 16;
    copy(arrA, arrA + n, arrB);

    Stats sA = buildHeapBottomUp(arrA, n);
    cout << "Method A (bottom-up sift-down):\n";
    cout << "  Comparisons: " << sA.comparisons << "  Swaps: " << sA.swaps << "\n";

    Stats sB = buildHeapTopDown(arrB, n);
    cout << "Method B (top-down bubble-up):\n";
    cout << "  Comparisons: " << sB.comparisons << "  Swaps: " << sB.swaps << "\n";

    // HeapSort
    int arrC[] = {4, 10, 3, 5, 1, 8, 7, 6, 2, 9};
    heapSort(arrC, 10);
    cout << "\nHeapSort result: ";
    for (int i = 0; i < 10; i++) cout << arrC[i] << " ";
    cout << "\n";

    // UnorderedOptArray
    UnorderedOptArray oa;
    for (int v : {5, 3, 8, 1, 9, 2}) oa.insert(v);
    cout << "\nArray: "; oa.print();
    oa.search(8);
    cout << "After search(8): "; oa.print();   // 8 should shift left
    oa.remove(3);
    cout << "After remove(3): "; oa.print();

    return 0;
}
