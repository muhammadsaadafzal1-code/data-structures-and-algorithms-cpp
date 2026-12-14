// Automated tests for the DSA library. Every check prints PASS/FAIL
// and the program exits non-zero if anything fails, so it can run in CI.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "Algorithms.h"
#include "BinarySearchTree.h"
#include "DynamicArray.h"
#include "Graph.h"
#include "HashTable.h"
#include "LinkedList.h"
#include "MinHeap.h"
#include "StackQueue.h"

namespace {
int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        ++passed;
        std::cout << "PASS  " << name << '\n';
    } else {
        ++failed;
        std::cout << "FAIL  " << name << '\n';
    }
}

bool sortedAscending(const std::vector<int>& values) {
    return std::is_sorted(values.begin(), values.end());
}
}  // namespace

int main() {
    // Dynamic array
    {
        DynamicArray<int> array;
        for (int i = 1; i <= 100; ++i) array.pushBack(i);
        check(array.size() == 100 && array.at(99) == 100,
              "DynamicArray grows to 100 elements");
        array.insert(0, 0);
        array.erase(0);
        check(array.at(0) == 1 && array.indexOf(50) == 49,
              "DynamicArray insert/erase/indexOf");
    }

    // Linked list
    {
        LinkedList<int> list;
        list.pushBack(1);
        list.pushBack(2);
        list.pushFront(0);
        check(list.toVector() == std::vector<int>({0, 1, 2}),
              "LinkedList pushFront/pushBack order");
        list.reverse();
        check(list.toVector() == std::vector<int>({2, 1, 0}),
              "LinkedList reverse");
        check(list.remove(1) && !list.contains(1), "LinkedList remove");
    }

    // Stack and queue
    {
        Stack<int> stack;
        stack.push(1);
        stack.push(2);
        check(stack.pop() == 2 && stack.pop() == 1 && stack.empty(),
              "Stack is LIFO");
        Queue<int> queue;
        queue.enqueue(1);
        queue.enqueue(2);
        check(queue.dequeue() == 1 && queue.dequeue() == 2 && queue.empty(),
              "Queue is FIFO");
    }

    // Binary search tree
    {
        BinarySearchTree tree;
        for (int v : {50, 30, 70, 20, 40, 60, 80}) tree.insert(v);
        check(tree.inorder() ==
                  std::vector<int>({20, 30, 40, 50, 60, 70, 80}),
              "BST in-order traversal is sorted");
        check(tree.contains(60) && !tree.contains(61), "BST contains");
        tree.erase(50);  // root with two children
        check(!tree.contains(50) && tree.size() == 6 &&
                  sortedAscending(tree.inorder()),
              "BST erase root keeps ordering");
    }

    // Hash table (enough keys to force rehashing)
    {
        HashTable table;
        for (int i = 0; i < 200; ++i) {
            table.put("key" + std::to_string(i), i * 2);
        }
        int value = 0;
        check(table.size() == 200 && table.get("key150", value) &&
                  value == 300,
              "HashTable stores 200 keys across rehashes");
        table.put("key150", 999);
        check(table.get("key150", value) && value == 999,
              "HashTable updates an existing key");
        check(table.remove("key150") && !table.contains("key150"),
              "HashTable remove");
    }

    // Min-heap
    {
        MinHeap<int> heap;
        for (int v : {42, 7, 19, 73, 3, 25, 7}) heap.push(v);
        std::vector<int> popped;
        while (!heap.empty()) popped.push_back(heap.pop());
        check(popped == std::vector<int>({3, 7, 7, 19, 25, 42, 73}),
              "MinHeap pops in ascending order");
    }

    // Sorting: every algorithm on the same messy input, plus edge cases
    {
        std::vector<int> input = {64, 25, 12, 22, 11, 90, 33, 25, -5, 0};
        std::vector<int> expected = input;
        std::sort(expected.begin(), expected.end());

        auto testSort = [&](const std::string& name,
                            void (*sortFn)(std::vector<int>&)) {
            std::vector<int> values = input;
            sortFn(values);
            std::vector<int> empty;
            sortFn(empty);
            std::vector<int> single = {7};
            sortFn(single);
            check(values == expected && empty.empty() &&
                      single == std::vector<int>({7}),
                  name);
        };
        testSort("Bubble sort", algorithms::bubbleSort<int>);
        testSort("Selection sort", algorithms::selectionSort<int>);
        testSort("Insertion sort", algorithms::insertionSort<int>);
        testSort("Merge sort", algorithms::mergeSort<int>);
        testSort("Quick sort", algorithms::quickSort<int>);
    }

    // Searching
    {
        std::vector<int> values = {11, 12, 22, 25, 33, 64, 90};
        check(algorithms::linearSearch(values, 25) == 3 &&
                  algorithms::linearSearch(values, 99) == -1,
              "Linear search found / not found");
        check(algorithms::binarySearch(values, 11) == 0 &&
                  algorithms::binarySearch(values, 90) == 6 &&
                  algorithms::binarySearch(values, 50) == -1,
              "Binary search edges / not found");
    }

    // Graph
    {
        Graph graph(6);
        graph.addEdge(0, 1, 4);
        graph.addEdge(0, 2, 2);
        graph.addEdge(1, 3, 5);
        graph.addEdge(2, 3, 8);
        graph.addEdge(2, 4, 10);
        graph.addEdge(3, 5, 2);
        graph.addEdge(4, 5, 3);
        check(graph.bfs(0).size() == 6 && graph.bfs(0).front() == 0,
              "BFS visits every vertex");
        check(graph.dfs(0).size() == 6, "DFS visits every vertex");
        check(graph.dijkstra(0) == std::vector<int>({0, 4, 2, 9, 12, 11}),
              "Dijkstra shortest distances");
    }

    // Dynamic programming
    {
        check(algorithms::fibonacci(0) == 0 &&
                  algorithms::fibonacci(10) == 55 &&
                  algorithms::fibonacci(50) == 12586269025LL,
              "Memoised Fibonacci");
        check(algorithms::knapsack({10, 20, 30}, {60, 100, 120}, 50) == 220,
              "0/1 knapsack");
        check(algorithms::longestCommonSubsequence("ABCBDAB", "BDCABA") == 4,
              "Longest common subsequence");
    }

    std::cout << "\n"
              << passed << " passed, " << failed << " failed.\n";
    return failed == 0 ? 0 : 1;
}
