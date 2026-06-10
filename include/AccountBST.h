#pragma once
#include "Account.h"
#include "AccountTypes.h"
#include <vector>
using namespace std;

// ── BST Node ──────────────────────────────────────────────────────────────────
struct BSTNode {
    string   accountNumber;   // key
    Account* account;         // pointer to actual account
    BSTNode* left;
    BSTNode* right;

    BSTNode(string accNum, Account* acc)
        : accountNumber(accNum), account(acc), left(nullptr), right(nullptr) {}
};

// ── BST — O(log n) account search ────────────────────────────────────────────
class AccountBST {
private:
    BSTNode* root;

    BSTNode* insert(BSTNode* node, string accNum, Account* acc);
    Account* search(BSTNode* node, const string& accNum) const;
    BSTNode* findMin(BSTNode* node);
    BSTNode* deleteNode(BSTNode* node, const string& accNum);
    void inorder(BSTNode* node, vector<Account*>& result) const;
    void destroyTree(BSTNode* node);

public:
    AccountBST();
    ~AccountBST();

    void     insert(string accNum, Account* acc);
    Account* search(const string& accNum) const;
    void     remove(const string& accNum);
    vector<Account*> getAllSorted() const;
    bool isEmpty() const { return root == nullptr; }
};
