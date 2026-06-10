#pragma once
#include "Transaction.h"
#include <string>
using namespace std;

// ── Stack — Undo Last Transaction (Admin Feature) ─────────────────────────────
class TransactionStack {
private:
    struct StackNode {
        Transaction* data;
        StackNode* next;
        StackNode(Transaction* t) : data(t), next(nullptr) {}
    };
    StackNode* top;
    int size;

public:
    TransactionStack();
    ~TransactionStack();

    void push(Transaction* t);
    Transaction* pop();
    Transaction* peek() const;

    bool isEmpty() const { return top == nullptr; }
    int  getSize() const { return size; }
};


// ── Pending Transfer Request ──────────────────────────────────────────────────
struct TransferRequest {
    string requestID;
    string fromAccount;
    string toAccount;
    double amount;
    string requestedBy;
    string dateTime;
    string status;  // "Pending", "Approved", "Rejected"
};

// ── Queue — Pending Transfer Requests ────────────────────────────────────────
class TransferQueue {
private:
    struct QueueNode {
        TransferRequest data;
        QueueNode* next;
        QueueNode(TransferRequest r) : data(r), next(nullptr) {}
    };
    QueueNode* front;
    QueueNode* rear;
    int size;

public:
    TransferQueue();
    ~TransferQueue();

    void enqueue(TransferRequest req);
    TransferRequest dequeue();
    TransferRequest peekFront() const;

    bool isEmpty()  const { return front == nullptr; }
    int  getSize()  const { return size; }
    void displayAll() const;
};
