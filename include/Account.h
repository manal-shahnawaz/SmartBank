#pragma once
#include <string>
#include <iostream>
#include "Colors.h"
#include "Transaction.h"
using namespace std;

// ── Abstract Account Base Class ───────────────────────────────────────────────
class Account {
protected:
    string accountNumber;
    string ownerID;
    string ownerName;
    double balance;
    bool   isFrozen;
    string createdDate;
    TransactionHistory history;  // Linked List inside every account

public:
    Account() : balance(0), isFrozen(false) {}
    Account(string accNum, string ownID, string ownName, double bal, string date)
        : accountNumber(accNum), ownerID(ownID), ownerName(ownName),
          balance(bal), isFrozen(false), createdDate(date) {}

    virtual ~Account() {}

    // Pure virtuals
    virtual bool deposit(double amount)  = 0;
    virtual bool withdraw(double amount) = 0;
    virtual string getType() const       = 0;
    virtual void displayDetails() const  = 0;
    virtual string toCSV() const         = 0;

    // Common operations
    void freeze()   { isFrozen = true; }
    void unfreeze() { isFrozen = false; }

    void addToHistory(Transaction* t)  { history.addTransaction(t); }
    void showHistory()    const        { history.displayAll(); }
    void showLastN(int n) const        { history.displayLast(n); }
    Transaction* undoLast()            { return history.removeLast(); }
    TransactionHistory& getHistory()   { return history; }

    // Getters
    string getAccountNumber() const { return accountNumber; }
    string getOwnerID()       const { return ownerID; }
    string getOwnerName()     const { return ownerName; }
    double getBalance()       const { return balance; }
    bool   getFrozen()        const { return isFrozen; }
    string getCreatedDate()   const { return createdDate; }

    void displayBasic() const;
};
