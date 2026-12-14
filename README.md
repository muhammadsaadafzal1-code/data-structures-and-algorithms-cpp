# Data Structures & Algorithms in C++

A from-scratch C++17 implementation of the core data structures and
algorithms every software engineer is expected to know — no `std::`
container shortcuts for the structures themselves. It ships with a
runnable demo and an automated test suite (**27 checks, all passing**).

## What's inside

| Area | Implementations |
| --- | --- |
| Linear structures | Dynamic array (raw memory, doubling growth), singly linked list (head + tail), stack, queue |
| Trees & heaps | Binary search tree (insert / search / delete / 3 traversals), binary min-heap priority queue |
| Hashing | Hash table with separate chaining and automatic rehashing at load factor 0.75 |
| Sorting | Bubble, selection, insertion, merge and quick sort (median-of-three pivot) |
| Searching | Linear search, binary search |
| Graphs | Adjacency-list graph with BFS, DFS and Dijkstra's shortest path |
| Dynamic programming | Memoised Fibonacci, 0/1 knapsack, longest common subsequence |

## Complexity cheat sheet

| Operation | Average | Worst case | Notes |
| --- | --- | --- | --- |
| Dynamic array `pushBack` | O(1) amortised | O(n) on resize | capacity doubles |
| Linked list `pushBack` / `pushFront` | O(1) | O(1) | tail pointer |
| Stack push/pop, queue enqueue/dequeue | O(1) | O(1) | linked nodes |
| BST search / insert / delete | O(log n) | O(n) | worst case = degenerate tree |
| Hash table put / get / remove | O(1) | O(n) | chaining + rehashing |
| Heap push / pop | O(log n) | O(log n) | array-backed binary heap |
| Bubble / selection / insertion sort | O(n²) | O(n²) | insertion is O(n) if nearly sorted |
| Merge sort | O(n log n) | O(n log n) | O(n) extra space, stable |
| Quick sort | O(n log n) | O(n²) | median-of-three pivot in practice |
| Binary search | O(log n) | O(log n) | input must be sorted |
| BFS / DFS | O(V + E) | O(V + E) | adjacency list |
| Dijkstra (binary heap) | O((V + E) log V) | O((V + E) log V) | non-negative weights |
| Knapsack DP | O(n × capacity) | O(n × capacity) | 1-D table, backwards iteration |
| LCS DP | O(m × n) | O(m × n) | 2-D table |

## Build, run, test

Requires a C++17 compiler (`g++` on Linux/macOS/MinGW, or Visual Studio).

```bash
make          # build the demo
make run      # build + run the demo
make test     # build + run the automated tests
```

Or manually:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -o dsa_demo src/main.cpp
./dsa_demo

g++ -std=c++17 -Wall -Wextra -Iinclude -o dsa_tests tests/tests.cpp
./dsa_tests
```

## Example output

```text
=== Binary search tree ===
In-order (sorted): 20 30 40 50 60 70 80
Pre-order: 50 30 20 40 70 60 80
Contains 40: yes, height: 3

=== Min-heap / priority queue ===
Popping in priority order: 3 7 19 25 42 73

=== Graph: BFS, DFS, Dijkstra ===
BFS from 0: 0 1 2 3 4 5
DFS from 0: 0 1 3 2 4 5
Dijkstra distances from 0: 0 4 2 9 12 11

=== Dynamic programming ===
Fibonacci(30) = 832040
Knapsack (capacity 50) = 220
LCS("ABCBDAB", "BDCABA") = 4
```

Test run:

```text
PASS  DynamicArray grows to 100 elements
PASS  BST erase root keeps ordering
PASS  HashTable stores 200 keys across rehashes
PASS  Dijkstra shortest distances
...
27 passed, 0 failed.
```

## Project structure

```text
.
├── include/
│   ├── DynamicArray.h       # resizable array, raw dynamic memory
│   ├── LinkedList.h         # singly linked list
│   ├── StackQueue.h         # stack + queue on linked nodes
│   ├── BinarySearchTree.h
│   ├── HashTable.h          # chaining + rehashing
│   ├── MinHeap.h            # priority queue
│   ├── Graph.h              # BFS / DFS / Dijkstra
│   └── Algorithms.h         # sorting, searching, DP
├── src/
│   └── main.cpp             # demo of everything
├── tests/
│   └── tests.cpp            # assert-style PASS/FAIL test suite
├── Makefile
└── README.md
```

## Design notes

- Header-only library: drop `include/` into any project and `#include`
  what you need.
- Templates are used where the structure is type-generic
  (`DynamicArray<T>`, `Stack<T>`, `MinHeap<T>`, sorting/searching).
- Every structure manages its own memory (destructors free all nodes)
  and throws `std::out_of_range` on invalid access instead of crashing.
- The tests cover edge cases: empty/single-element sorts, BST root
  deletion with two children, hash-table rehashing with 200 keys, and
  known-answer checks for Dijkstra, knapsack and LCS.

## Author

Muhammad Saad Afzal — [github.com/muhammadsaadafzal1-code](https://github.com/muhammadsaadafzal1-code)
