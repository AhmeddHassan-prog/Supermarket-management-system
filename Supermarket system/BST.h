#ifndef BST_H
#define BST_H
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct BSTNode {
    string category;
    vector<int> productIds;
    BSTNode* left;
    BSTNode* right;

    BSTNode(string cat, int id) : category(cat), left(nullptr), right(nullptr) {
        productIds.push_back(id);
    }
};

class BST {
private:
    BSTNode* root;

    BSTNode* insertHelper(BSTNode* node, string cat, int id) {
        if (node == nullptr) {
            return new BSTNode(cat, id);
        }

        if (cat < node->category) {
            node->left = insertHelper(node->left, cat, id);
        } else if (cat > node->category) {
            node->right = insertHelper(node->right, cat, id);
        } else {
            node->productIds.push_back(id);
        }
        return node;
    }

    BSTNode* findHelper(BSTNode* node, string cat) {
        if (node == nullptr || node->category == cat) {
            return node;
        }
        if (cat < node->category) {
            return findHelper(node->left, cat);
        }
        return findHelper(node->right, cat);
    }

    void inorderHelper(BSTNode* node, vector<string>& cats) {
        if (node != nullptr) {
            inorderHelper(node->left, cats);
            cats.push_back(node->category);
            inorderHelper(node->right, cats);
        }
    }

    void destroyTree(BSTNode* node) {
        if (node != nullptr) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroyTree(root); }

    void insert(string category, int productId) {
        root = insertHelper(root, category, productId);
    }

    vector<int> getProductsByCategory(string category) {
        BSTNode* node = findHelper(root, category);
        if (node != nullptr) {
            return node->productIds;
        }
        return vector<int>();
    }

    vector<string> getAllCategories() {
        vector<string> cats;
        inorderHelper(root, cats);
        return cats;
    }
};

#endif
