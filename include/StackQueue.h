#pragma once

#include <cstddef>
#include <stdexcept>

// Stack (LIFO) built on a singly linked list: every operation is O(1).
template <typename T>
class Stack {
private:
    struct Node {
        T value;
        Node* next;
        Node(const T& v, Node* n) : value(v), next(n) {}
    };
    Node* topNode;
    std::size_t count;

public:
    Stack() : topNode(nullptr), count(0) {}
    ~Stack() {
        while (topNode != nullptr) {
            Node* next = topNode->next;
            delete topNode;
            topNode = next;
        }
    }
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& value) {
        topNode = new Node(value, topNode);
        ++count;
    }
    T pop() {
        if (topNode == nullptr) throw std::out_of_range("pop on empty stack");
        Node* old = topNode;
        T value = old->value;
        topNode = old->next;
        delete old;
        --count;
        return value;
    }
    const T& top() const {
        if (topNode == nullptr) throw std::out_of_range("top on empty stack");
        return topNode->value;
    }
    std::size_t size() const { return count; }
    bool empty() const { return count == 0; }
};

// Queue (FIFO) with head + tail pointers: enqueue/dequeue are O(1).
template <typename T>
class Queue {
private:
    struct Node {
        T value;
        Node* next;
        Node(const T& v) : value(v), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    std::size_t count;

public:
    Queue() : head(nullptr), tail(nullptr), count(0) {}
    ~Queue() {
        while (head != nullptr) {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(const T& value) {
        Node* node = new Node(value);
        if (tail == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        ++count;
    }
    T dequeue() {
        if (head == nullptr) throw std::out_of_range("dequeue on empty queue");
        Node* old = head;
        T value = old->value;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete old;
        --count;
        return value;
    }
    const T& front() const {
        if (head == nullptr) throw std::out_of_range("front on empty queue");
        return head->value;
    }
    std::size_t size() const { return count; }
    bool empty() const { return count == 0; }
};
