#include "BST.h"

BST::BST() = default;

BST::~BST() { destroy(root_); }

Symbols* BST::findOrInsert(const std::string& id, int initValue) {
    if (!root_) {
        root_ = new Node(Symbols(id, initValue));
        return &root_->sym;
    }

    Node* cur = root_;
    while (true) {
        if (id == cur->sym.identifier()) return &cur->sym;
        if (id < cur->sym.identifier()) {
            if (!cur->left) {
                cur->left = new Node(Symbols(id, initValue));
                return &cur->left->sym;
            }
            cur = cur->left;
        } else {
            if (!cur->right) {
                cur->right = new Node(Symbols(id, initValue));
                return &cur->right->sym;
            }
            cur = cur->right;
        }
    }
}

void BST::inOrderLines(std::vector<std::string>& lines) const { inOrder(root_, lines); }

void BST::inOrder(const Node* node, std::vector<std::string>& lines) {
    if (!node) return;
    inOrder(node->left, lines);
    lines.push_back(node->sym.toString());
    inOrder(node->right, lines);
}

void BST::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

