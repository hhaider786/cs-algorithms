# cs-algorithms

Clean C++ and Python implementations of classical algorithms and data structures from coursework at Information Technology University (ITU), Lahore.

**Courses covered:**
- CS243: Data Structures and Algorithms (Fall 2022)
- CS201: Artificial Intelligence (Fall 2021)

---

## Repository Structure

```
cs-algorithms/
├── recursion/
│   └── recursion.cpp          # Lab 3 — iterative vs recursive: factorial, max, bubble sort,
│                              #          binary search, palindrome check, Fibonacci
├── sorting/
│   └── counting_sort.cpp      # Lab 5 Q3 — Counting Sort: O(n+k) non-comparison sort
├── data-structures/
│   ├── priority_queue.cpp     # Lab 5 Q1-Q2 — max-heap backed PriorityQueue (Task objects)
│   ├── heap_sort.cpp          # Lab 6 — HeapSort + both buildHeap methods + UnorderedOptArray
│   └── binary_search_tree.cpp # Assignment — BSTree: insert, search, delete, traversals
└── ai/
    └── tic_tac_toe_minimax.py # AI Assignment 02 — Minimax Tic-Tac-Toe (unbeatable AI)
```

---

## Implementations

### `recursion/recursion.cpp` — Lab 3

Iterative and recursive implementations of six classic problems, with complexity comparisons:

| Problem | Iterative | Recursive | Complexity |
|---|---|---|---|
| Factorial | Loop product | `n * (n-1)!` | O(n) both |
| Array max | Linear scan | Compare head with rest | O(n) both; recursive uses O(n) stack |
| Bubble sort | Nested loops | One pass per call | O(n²) both |
| Binary search | — | Halve search range | O(log n) |
| Palindrome | — | Strip outer digits, recurse inward | O(d) — d = digits |
| Fibonacci | Rolling two vars | `f(n-1) + f(n-2)` | O(n) vs O(2ⁿ) |

Key observation: `int` overflows at approximately F(46); values beyond that require `long long` or arbitrary precision.

---

### `sorting/counting_sort.cpp` — Lab 5 Q3

Implements the "mystery algorithm" from the lab pseudocode — identified as **Counting Sort**.

**Algorithm:**
1. Find max element
2. Build count array `count[0..max]`
3. Count occurrences of each value
4. Convert to cumulative prefix sums
5. Place elements into output using cumulative counts (reverse iteration for stability)

**Complexity:** O(n + k) time and space, where k = max value. Beats the O(n log n) lower bound for comparison sorts when k = O(n).

---

### `data-structures/priority_queue.cpp` — Lab 5 Q1-Q2

Max-heap backed `PriorityQueue` storing `Task` objects (priority + description).

**Heap stored 1-indexed** so parent/child arithmetic stays clean:
- Parent of `i` → `i/2`
- Left child → `2i`
- Right child → `2i+1`

| Operation | Method | Complexity |
|---|---|---|
| Insert | Append + bubble up | O(log n) |
| RemoveMax | Replace root with last + sift down | O(log n) |
| Peek | `heap[1]` | O(1) |

---

### `data-structures/heap_sort.cpp` — Lab 6

**Lab Q1:** Two buildHeap methods compared via `Stats` struct (comparisons + swaps):

| Method | Strategy | Complexity | Why |
|---|---|---|---|
| A — bottom-up sift-down | Last non-leaf → root, sift each down | O(n) | Lower nodes do less work |
| B — top-down bubble-up | Treat each element as a new insert | O(n log n) | Equivalent to n insertions |

**Lab Q2:** HeapSort = Method A buildHeap + repeated swap(root, last) + siftDown → O(n log n) in-place.

**Lab Q3:** `UnorderedOptArray` — optimised unordered array:
- Insert: O(1) — append to end
- Remove: O(1) — overwrite target with last element (avoids shifting)
- Search: O(n) — linear scan with **move-to-left heuristic** (swaps hit element with left neighbour so frequently accessed elements migrate toward the front)

---

### `data-structures/binary_search_tree.cpp` — BSTree Assignment

Recursive BST with all standard operations:

| Operation | Complexity |
|---|---|
| Insert | O(h) |
| Search | O(h) |
| Delete | O(h) — three cases: leaf, one child, two children (inorder successor) |
| Inorder / Pre / Post traversal | O(n) |

`h` = tree height (O(log n) for balanced trees, O(n) worst case for sorted input).

---

### `ai/tic_tac_toe_minimax.py` — AI Assignment 02

Unbeatable Tic-Tac-Toe AI using the **Minimax algorithm**.

**Board encoding:** `0` = empty, `+1` = Computer, `-1` = Human

**Key functions:**
- `evaluate(state)` — terminal score: +1 (computer wins), -1 (human wins), 0 (draw)
- `wins(state, player)` — checks all 8 win conditions (3 rows, 3 cols, 2 diagonals)
- `minimax(state, depth, player)` — returns `[best_row, best_col, best_score]`
  - Computer (`+1`) maximises score; Human (`-1`) minimises
  - Depth = number of empty cells remaining

The computer randomises its first move (all openings are equally optimal) and plays perfectly from depth ≤ 8.

**To play:**
```bash
pip install numpy
python tic_tac_toe_minimax.py
```

---

## Course Context

| Course | Code | Institution | Year |
|---|---|---|---|
| Data Structures and Algorithms | CS243 | ITU Lahore | Fall 2022 |
| Artificial Intelligence | CS201 | ITU Lahore | Fall 2021 |

**Degree:** BSc Computer Science (BSCS19032), Information Technology University, Lahore
