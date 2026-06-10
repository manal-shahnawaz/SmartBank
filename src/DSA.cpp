#include "DSA.h"

// ── TransactionStack ──────────────────────────────────────────────────────────

TransactionStack::TransactionStack() : top(nullptr), size(0) {}

TransactionStack::~TransactionStack() {
    while (top) {
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
}

void TransactionStack::push(Transaction* t) {
    StackNode* node = new StackNode(t);
    node->next = top;
    top = node;
    size++;
}

Transaction* TransactionStack::pop() {
    if (!top) return nullptr;
    StackNode* temp = top;
    Transaction* t  = temp->data;
    top = top->next;
    delete temp;
    size--;
    return t;
}

Transaction* TransactionStack::peek() const {
    return top ? top->data : nullptr;
}

// ── TransferQueue ─────────────────────────────────────────────────────────────

TransferQueue::TransferQueue() : front(nullptr), rear(nullptr), size(0) {}

TransferQueue::~TransferQueue() {
    while (front) {
        QueueNode* temp = front;
        front = front->next;
        delete temp;
    }
}

void TransferQueue::enqueue(TransferRequest req) {
    QueueNode* node = new QueueNode(req);
    if (!rear) {
        front = rear = node;
    } else {
        rear->next = node;
        rear = node;
    }
    size++;
}

TransferRequest TransferQueue::dequeue() {
    if (!front) {
        return TransferRequest{};
    }
    TransferRequest req = front->data;
    QueueNode* temp = front;
    front = front->next;
    if (!front) rear = nullptr;
    delete temp;
    size--;
    return req;
}

TransferRequest TransferQueue::peekFront() const {
    if (!front) return TransferRequest{};
    return front->data;
}

void TransferQueue::displayAll() const {
    if (!front) {
        Display::printWarning("No pending transfers.");
        return;
    }
    QueueNode* curr = front;
    Display::printLine();
    cout << BOLD_WHITE << "  PENDING TRANSFER REQUESTS\n" << RESET;
    Display::printLine();
    while (curr) {
        TransferRequest& r = curr->data;
        cout << "  " << CYAN  << r.requestID    << RESET
             << "  " << WHITE << r.fromAccount  << RESET
             << " -> " << MAGENTA << r.toAccount << RESET
             << "  " << BOLD_YELLOW << r.amount << " PKR" << RESET
             << "  [" << YELLOW << r.status << RESET << "]\n";
        curr = curr->next;
    }
    Display::printLine();
}
