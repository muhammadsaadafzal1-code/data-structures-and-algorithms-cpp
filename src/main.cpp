// Demo program: shows every data structure and algorithm in the
// library working on small, readable examples.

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

template <typename T>
void printVector(const std::string& label, const std::vector<T>& values) {
    std::cout << label << ": ";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << values[i];
    }
    std::cout << '\n';
}

void heading(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

}  // namespace

int main() {
    std::cout << "Data Structures & Algorithms in C++ - demo\n";

    heading("Dynamic array");
    DynamicArray<int> array;
    for (int value : {10, 20, 30, 40}) array.pushBack(value);
    array.insert(1, 15);
    std::cout << "After pushBack + insert(1, 15), size = " << array.size()
              << ", element[2] = " << array.at(2)
              << ", index of 40 = " << array.indexOf(40) << '\n';

    heading("Linked list");
    LinkedList<int> list;
    for (int value : {1, 2, 3, 4}) list.pushBack(value);
    list.reverse();
    printVector("Reversed list", list.toVector());

    heading("Stack and queue");
    Stack<std::string> stack;
    stack.push("first");
    stack.push("second");
    std::cout << "Stack pop (LIFO): " << stack.pop() << '\n';
    Queue<std::string> queue;
    queue.enqueue("first");
    queue.enqueue("second");
    std::cout << "Queue dequeue (FIFO): " << queue.dequeue() << '\n';

    heading("Binary search tree");
    BinarySearchTree tree;
    for (int value : {50, 30, 70, 20, 40, 60, 80}) tree.insert(value);
    printVector("In-order (sorted)", tree.inorder());
    printVector("Pre-order", tree.preorder());
    std::cout << "Contains 40: " << (tree.contains(40) ? "yes" : "no")
              << ", height: " << tree.height() << '\n';

    heading("Hash table");
    HashTable ages;
    ages.put("Ali", 21);
    ages.put("Fatima", 22);
    ages.put("Usman", 20);
    int age = 0;
    ages.get("Fatima", age);
    std::cout << "Fatima's age: " << age << " (stored in " << ages.bucketCount()
              << " buckets)\n";

    heading("Min-heap / priority queue");
    MinHeap<int> heap;
    for (int value : {42, 7, 19, 73, 3, 25}) heap.push(value);
    std::cout << "Popping in priority order:";
    while (!heap.empty()) std::cout << ' ' << heap.pop();
    std::cout << '\n';

    heading("Sorting and searching");
    std::vector<int> values = {64, 25, 12, 22, 11, 90, 33};
    printVector("Before", values);
    algorithms::quickSort(values);
    printVector("After quick sort", values);
    std::cout << "Binary search for 33 -> index "
              << algorithms::binarySearch(values, 33) << '\n';

    heading("Graph: BFS, DFS, Dijkstra");
    Graph graph(6);
    graph.addEdge(0, 1, 4);
    graph.addEdge(0, 2, 2);
    graph.addEdge(1, 3, 5);
    graph.addEdge(2, 3, 8);
    graph.addEdge(2, 4, 10);
    graph.addEdge(3, 5, 2);
    graph.addEdge(4, 5, 3);
    printVector("BFS from 0", graph.bfs(0));
    printVector("DFS from 0", graph.dfs(0));
    printVector("Dijkstra distances from 0", graph.dijkstra(0));

    heading("Dynamic programming");
    std::cout << "Fibonacci(30) = " << algorithms::fibonacci(30) << '\n';
    std::cout << "Knapsack (capacity 50) = "
              << algorithms::knapsack({10, 20, 30}, {60, 100, 120}, 50)
              << '\n';
    std::cout << "LCS(\"ABCBDAB\", \"BDCABA\") = "
              << algorithms::longestCommonSubsequence("ABCBDAB", "BDCABA")
              << '\n';

    std::cout << "\nDemo finished. Run `make test` for the automated tests.\n";
    return 0;
}
