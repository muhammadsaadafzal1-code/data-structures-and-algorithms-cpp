#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

// Singly linked list with head + tail pointers, so appending is O(1).
template <typename T>
class LinkedList {
private:
    struct Node {
        T value;
        Node* next;
        Node(const T& v, Node* n = nullptr) : value(v), next(n) {}
    };
    Node* head;
    Node* tail;
    std::size_t count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedList() { clear(); }
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void clear() {
        while (head != nullptr) {
            Node* next = head->next;
            delete head;
            head = next;
        }
        tail = nullptr;
        count = 0;
    }

    void pushFront(const T& value) {
        head = new Node(value, head);
        if (tail == nullptr) tail = head;
        ++count;
    }

    void pushBack(const T& value) {
        Node* node = new Node(value);
        if (tail == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        ++count;
    }

    void popFront() {
        if (head == nullptr) throw std::out_of_range("popFront on empty list");
        Node* old = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete old;
        --count;
    }

    bool remove(const T& value) {
        Node* current = head;
        Node* previous = nullptr;
        while (current != nullptr) {
            if (current->value == value) {
                if (previous == nullptr) {
                    head = current->next;
                } else {
                    previous->next = current->next;
                }
                if (current == tail) tail = previous;
                delete current;
                --count;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    bool contains(const T& value) const {
        for (Node* n = head; n != nullptr; n = n->next) {
            if (n->value == value) return true;
        }
        return false;
    }

    void reverse() {
        Node* previous = nullptr;
        Node* current = head;
        tail = head;
        while (current != nullptr) {
            Node* next = current->next;
            current->next = previous;
            previous = current;
            current = next;
        }
        head = previous;
    }

    std::vector<T> toVector() const {
        std::vector<T> result;
        for (Node* n = head; n != nullptr; n = n->next) result.push_back(n->value);
        return result;
    }

    std::size_t size() const { return count; }
    bool empty() const { return count == 0; }
};
