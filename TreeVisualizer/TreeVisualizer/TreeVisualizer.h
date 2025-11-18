#pragma once
#include <vector>

class BinaryTreeNode {
public:
    int value;
    BinaryTreeNode* left;
    BinaryTreeNode* right;

    BinaryTreeNode(int val) : value(val), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    BinaryTreeNode* root;
    int treeSize;

    void deleteSubtree(BinaryTreeNode* node) {
        if (node != nullptr) {
            deleteSubtree(node->left);
            deleteSubtree(node->right);
            delete node;
            treeSize--;
        }
    }

    void findMaxAndLeafCountHelper(BinaryTreeNode* node, int& maxValue, int& leafCount) {
        if (node != nullptr) {
            if (node->value > maxValue) {
                maxValue = node->value;
                leafCount = 0;
            }

            if (node->left == nullptr && node->right == nullptr) {
                if (node->value == maxValue) {
                    leafCount++;
                }
            }

            findMaxAndLeafCountHelper(node->left, maxValue, leafCount);
            findMaxAndLeafCountHelper(node->right, maxValue, leafCount);
        }
    }

    BinaryTreeNode* removeGreaterThanHelper(BinaryTreeNode* node, int threshold) {
        if (node == nullptr) {
            return nullptr;
        }

        if (node->value > threshold) {
            BinaryTreeNode* leftSubtree = removeGreaterThanHelper(node->left, threshold);
            deleteSubtree(node->right);
            delete node;
            treeSize--;
            return leftSubtree;
        }
        else {
            node->left = removeGreaterThanHelper(node->left, threshold);
            node->right = removeGreaterThanHelper(node->right, threshold);
            return node;
        }
    }

public:
    BinarySearchTree() : root(nullptr), treeSize(0) {}

    ~BinarySearchTree() {
        clear();
    }

    void insert(int value) {
        BinaryTreeNode** current = &root;

        while (*current != nullptr) {
            if (value <= (*current)->value) {
                current = &((*current)->left);
            }
            else {
                current = &((*current)->right);
            }
        }

        *current = new BinaryTreeNode(value);
        treeSize++;
    }

    void findMaxAndLeafCount(int& maxValue, int& leafCount) {
        maxValue = -2147483647;
        leafCount = 0;
        if (root != nullptr) {
            findMaxAndLeafCountHelper(root, maxValue, leafCount);
        }
    }

    void removeGreaterThan(int threshold) {
        root = removeGreaterThanHelper(root, threshold);
    }

    BinaryTreeNode* getRoot() {
        return root;
    }

    int size() {
        return treeSize;
    }

    void clear() {
        deleteSubtree(root);
        root = nullptr;
        treeSize = 0;
    }
};