#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

// Binary search tree of ints: smaller values go left, larger go right,
// so search/insert/delete are O(log n) on a reasonably balanced tree.
class BinarySearchTree {
private:
    struct Node {
        int value;
        Node* left;
        Node* right;
        explicit Node(int v) : value(v), left(nullptr), right(nullptr) {}
    };
    Node* root;
    std::size_t count;

    Node* insert(Node* node, int value) {
        if (node == nullptr) {
            ++count;
            return new Node(value);
        }
        if (value < node->value) {
            node->left = insert(node->left, value);
        } else if (value > node->value) {
            node->right = insert(node->right, value);
        }
        return node;  // duplicates are ignored
    }

    bool contains(Node* node, int value) const {
        if (node == nullptr) return false;
        if (value == node->value) return true;
        return value < node->value ? contains(node->left, value)
                                   : contains(node->right, value);
    }

    Node* minimum(Node* node) const {
        while (node->left != nullptr) node = node->left;
        return node;
    }

    Node* erase(Node* node, int value) {
        if (node == nullptr) return nullptr;
        if (value < node->value) {
            node->left = erase(node->left, value);
        } else if (value > node->value) {
            node->right = erase(node->right, value);
        } else {
            --count;
            if (node->left == nullptr || node->right == nullptr) {
                Node* child = node->left != nullptr ? node->left : node->right;
                delete node;
                return child;
            }
            // Two children: replace with the in-order successor.
            Node* successor = minimum(node->right);
            node->value = successor->value;
            ++count;  // the recursive erase below decrements again
            node->right = erase(node->right, successor->value);
        }
        return node;
    }

    void inorder(Node* node, std::vector<int>& out) const {
        if (node == nullptr) return;
        inorder(node->left, out);
        out.push_back(node->value);
        inorder(node->right, out);
    }
    void preorder(Node* node, std::vector<int>& out) const {
        if (node == nullptr) return;
        out.push_back(node->value);
        preorder(node->left, out);
        preorder(node->right, out);
    }
    void postorder(Node* node, std::vector<int>& out) const {
        if (node == nullptr) return;
        postorder(node->left, out);
        postorder(node->right, out);
        out.push_back(node->value);
    }
    int height(Node* node) const {
        if (node == nullptr) return 0;
        return 1 + std::max(height(node->left), height(node->right));
    }
    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BinarySearchTree() : root(nullptr), count(0) {}
    ~BinarySearchTree() { destroy(root); }
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    void insert(int value) { root = insert(root, value); }
    bool contains(int value) const { return contains(root, value); }
    void erase(int value) { root = erase(root, value); }
    std::size_t size() const { return count; }
    int height() const { return height(root); }

    std::vector<int> inorder() const {
        std::vector<int> out;
        inorder(root, out);
        return out;
    }
    std::vector<int> preorder() const {
        std::vector<int> out;
        preorder(root, out);
        return out;
    }
    std::vector<int> postorder() const {
        std::vector<int> out;
        postorder(root, out);
        return out;
    }
};
