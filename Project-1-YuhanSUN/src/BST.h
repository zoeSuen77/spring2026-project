#pragma once

#include "Symbols.h"

#include <string>
#include <vector>

class BST {
public:
    BST();
    ~BST();
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    Symbols* findOrInsert(const std::string& id, int initValue);
    void inOrderLines(std::vector<std::string>& lines) const;

private:
    struct Node {
        Symbols sym;
        Node* left = nullptr;
        Node* right = nullptr;
        explicit Node(Symbols s) : sym(std::move(s)) {}
    };

    static void destroy(Node* node);
    static void inOrder(const Node* node, std::vector<std::string>& lines);

    Node* root_ = nullptr;
};

