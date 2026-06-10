#include "Transaction.h"

// ── Transaction Methods ───────────────────────────────────────────────────────

void Transaction::display() const {
    cout << "  " << CYAN << transactionID << RESET;
    cout << "  " << YELLOW << dateTime << RESET;

    if (type == "Deposit")
        cout << "  " << BOLD_GREEN << "+" << amount << " PKR" << RESET;
    else if (type == "Withdraw")
        cout << "  " << BOLD_RED << "-" << amount << " PKR" << RESET;
    else
        cout << "  " << BOLD_YELLOW << "~" << amount << " PKR (Transfer)" << RESET;

    cout << "  Bal: " << WHITE << balanceAfter << " PKR" << RESET;

    if (!targetAccount.empty())
        cout << "  To: " << MAGENTA << targetAccount << RESET;

    cout << "  [" << (status == "Success" ? GREEN : RED) << status << RESET << "]\n";
}

string Transaction::toCSV() const {
    return transactionID + "," + accountNumber + "," + type + "," +
           to_string(amount) + "," + to_string(balanceAfter) + "," +
           targetAccount + "," + dateTime + "," + status;
}

// ── TransactionHistory Methods ────────────────────────────────────────────────

TransactionHistory::TransactionHistory() : head(nullptr), tail(nullptr), size(0) {}

TransactionHistory::~TransactionHistory() {
    Transaction* curr = head;
    while (curr) {
        Transaction* temp = curr;
        curr = curr->next;
        delete temp;
    }
}

void TransactionHistory::addTransaction(Transaction* t) {
    if (!head) {
        head = tail = t;
    } else {
        tail->next = t;
        tail = t;
    }
    size++;
}

void TransactionHistory::displayAll() const {
    if (!head) {
        Display::printWarning("No transactions found.");
        return;
    }
    Display::printLine();
    cout << BOLD_WHITE << "  ID          DATE-TIME            AMOUNT         BALANCE      STATUS\n" << RESET;
    Display::printLine();
    Transaction* curr = head;
    while (curr) {
        curr->display();
        curr = curr->next;
    }
    Display::printLine();
    cout << BOLD_CYAN << "  Total Transactions: " << size << RESET << "\n";
}

void TransactionHistory::displayLast(int n) const {
    vector<Transaction*> arr;
    Transaction* curr = head;
    while (curr) { arr.push_back(curr); curr = curr->next; }
    int count = (int)arr.size();

    int start = max(0, count - n);
    Display::printLine();
    cout << BOLD_WHITE << "  Last " << n << " Transactions\n" << RESET;
    Display::printLine();
    for (int i = start; i < count; i++) arr[i]->display();
}

Transaction* TransactionHistory::removeLast() {
    if (!head) return nullptr;
    if (head == tail) {
        Transaction* t = head;
        head = tail = nullptr;
        size--;
        t->next = nullptr;
        return t;
    }
    Transaction* curr = head;
    while (curr->next != tail) curr = curr->next;
    Transaction* t = tail;
    tail = curr;
    tail->next = nullptr;
    size--;
    t->next = nullptr;
    return t;
}
