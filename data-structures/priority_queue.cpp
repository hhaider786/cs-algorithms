/*
 * CS243: Data Structures and Algorithms — Lab 5 Q1-Q2: Priority Queue
 * Information Technology University, Lahore | Fall 2022
 * Muhammad Haider Mustafa | BSCS19032
 *
 * Implements a max-heap backed PriorityQueue that stores Task objects.
 * Heap stored in a 1-indexed array so parent/child arithmetic is clean:
 *   parent of i  → i/2
 *   left child   → 2i
 *   right child  → 2i+1
 */

#include <iostream>
#include <string>
using namespace std;

// ─── Task ─────────────────────────────────────────────────────────────────────

class Task {
    int    taskPriority;
    string taskDesc;
public:
    Task() : taskPriority(0), taskDesc("") {}
    Task(int p, const string& d) : taskPriority(p), taskDesc(d) {}

    int    getPriority() const { return taskPriority; }
    void   setPriority(int p)  { taskPriority = p; }
    string getDesc()    const  { return taskDesc; }
    void   setDesc(const string& d) { taskDesc = d; }
};

// ─── PriorityQueue (max-heap) ─────────────────────────────────────────────────

class PriorityQueue {
    static const int CAPACITY = 100;
    Task heap[CAPACITY + 1];   // 1-indexed
    int  size;

    // Bubble newly inserted element up until heap property restored
    void bubbleUp(int i) {
        while (i > 1 && heap[i].getPriority() > heap[i / 2].getPriority()) {
            swap(heap[i], heap[i / 2]);
            i /= 2;
        }
    }

    // Sift root down until heap property restored after removeMax
    void siftDown(int i) {
        while (2 * i <= size) {
            int child = 2 * i;                                    // left child
            if (child < size &&
                heap[child + 1].getPriority() > heap[child].getPriority())
                child++;                                           // right child is larger
            if (heap[i].getPriority() >= heap[child].getPriority()) break;
            swap(heap[i], heap[child]);
            i = child;
        }
    }

public:
    PriorityQueue() : size(0) {}

    // Insert: add at end, bubble up — O(log n)
    void insert(const Task& t) {
        if (size >= CAPACITY) { cout << "Queue full\n"; return; }
        heap[++size] = t;
        bubbleUp(size);
    }

    // RemoveMax: replace root with last element, shrink, sift down — O(log n)
    Task removeMax() {
        if (size == 0) { cout << "Queue empty\n"; return Task(); }
        Task max = heap[1];
        heap[1] = heap[size--];
        if (size > 0) siftDown(1);
        return max;
    }

    bool isEmpty() const { return size == 0; }

    void print() const {
        for (int i = 1; i <= size; i++)
            cout << "[P" << heap[i].getPriority() << " " << heap[i].getDesc() << "] ";
        cout << "\n";
    }
};

// ─── Driver ───────────────────────────────────────────────────────────────────

int main() {
    PriorityQueue pq;

    pq.insert(Task(3, "Write report"));
    pq.insert(Task(7, "Fix critical bug"));
    pq.insert(Task(1, "Reply to emails"));
    pq.insert(Task(5, "Code review"));
    pq.insert(Task(9, "Deploy hotfix"));

    cout << "Heap after insertions:\n";
    pq.print();

    cout << "\nRemoving tasks in priority order:\n";
    while (!pq.isEmpty()) {
        Task t = pq.removeMax();
        cout << "P" << t.getPriority() << " — " << t.getDesc() << "\n";
    }

    return 0;
}
