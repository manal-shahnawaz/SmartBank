#include "AccountBST.h"

AccountBST::AccountBST() : root(nullptr) {}

AccountBST::~AccountBST() {
    destroyTree(root);
}

// ── Private helpers ───────────────────────────────────────────────────────────

BSTNode* AccountBST::insert(BSTNode* node, string accNum, Account* acc) {
    if (!node) return new BSTNode(accNum, acc);
    if (accNum < node->accountNumber)
        node->left  = insert(node->left,  accNum, acc);
    else if (accNum > node->accountNumber)
        node->right = insert(node->right, accNum, acc);
    return node;
}

Account* AccountBST::search(BSTNode* node, const string& accNum) const {
    if (!node) return nullptr;
    if (accNum == node->accountNumber) return node->account;
    if (accNum  < node->accountNumber) return search(node->left,  accNum);
    return search(node->right, accNum);
}

BSTNode* AccountBST::findMin(BSTNode* node) {
    while (node->left) node = node->left;
    return node;
}

BSTNode* AccountBST::deleteNode(BSTNode* node, const string& accNum) {
    if (!node) return nullptr;
    if (accNum < node->accountNumber)
        node->left  = deleteNode(node->left,  accNum);
    else if (accNum > node->accountNumber)
        node->right = deleteNode(node->right, accNum);
    else {
        // Node found — 3 cases
        if (!node->left) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        } else if (!node->right) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        // Two children — replace with inorder successor
        BSTNode* successor = findMin(node->right);
        node->accountNumber = successor->accountNumber;
        node->account       = successor->account;
        node->right = deleteNode(node->right, successor->accountNumber);
    }
    return node;
}

void AccountBST::inorder(BSTNode* node, vector<Account*>& result) const {
    if (!node) return;
    inorder(node->left, result);
    result.push_back(node->account);
    inorder(node->right, result);
}

void AccountBST::destroyTree(BSTNode* node) {
    if (!node) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

// ── Public interface ──────────────────────────────────────────────────────────

void AccountBST::insert(string accNum, Account* acc) {
    root = insert(root, accNum, acc);
}

Account* AccountBST::search(const string& accNum) const {
    return search(root, accNum);
}

void AccountBST::remove(const string& accNum) {
    root = deleteNode(root, accNum);
}

vector<Account*> AccountBST::getAllSorted() const {
    vector<Account*> result;
    inorder(root, result);
    return result;
}
