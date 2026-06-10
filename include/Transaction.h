#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Colors.h"
using namespace std;

// ── Single Transaction (also acts as Linked List Node) ──────────────────────
struct Transaction {
    string transactionID;
    string accountNumber;
    string type;          // "Deposit", "Withdraw", "Transfer"
    double amount;
    double balanceAfter;
    string targetAccount; // for transfers
    string dateTime;
    string status;        // "Success" / "Failed"
    Transaction* next;    // Linked List pointer

    Transaction() : amount(0), balanceAfter(0), next(nullptr) {}

    Transaction(string id, string acc, string t, double amt, double bal,
                string target, string dt, string stat)
        : transactionID(id), accountNumber(acc), type(t), amount(amt),
          balanceAfter(bal), targetAccount(target), dateTime(dt),
          status(stat), next(nullptr) {}

    void display() const;
    string toCSV() const;
};

// ── Transaction History using Linked List ────────────────────────────────────
class TransactionHistory {
private:
    Transaction* head;
    Transaction* tail;
    int size;

public:
    TransactionHistory();
    ~TransactionHistory();

    void addTransaction(Transaction* t);
    void displayAll() const;
    void displayLast(int n) const;
    Transaction* removeLast();

    Transaction* getHead() const { return head; }
    int getSize() const { return size; }
};
