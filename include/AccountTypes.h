#pragma once
#include "Account.h"

// ── Savings Account ───────────────────────────────────────────────────────────
class SavingsAccount : public Account {
private:
    double interestRate;   // e.g. 0.05 = 5%
    double minBalance;     // e.g. 1000 PKR

public:
    SavingsAccount() : interestRate(0.05), minBalance(1000) {}

    SavingsAccount(string accNum, string ownID, string ownName,
                   double bal, string date,
                   double rate = 0.05, double minBal = 1000.0)
        : Account(accNum, ownID, ownName, bal, date),
          interestRate(rate), minBalance(minBal) {}

    bool deposit(double amount) override;
    bool withdraw(double amount) override;
    void applyInterest();

    string getType() const override       { return "Savings"; }
    void displayDetails() const override;
    string toCSV() const override;

    double getInterestRate() const { return interestRate; }
    double getMinBalance()   const { return minBalance; }
};


// ── Current Account ───────────────────────────────────────────────────────────
class CurrentAccount : public Account {
private:
    double overdraftLimit;  // e.g. 5000 PKR — can go negative up to this

public:
    CurrentAccount() : overdraftLimit(5000) {}

    CurrentAccount(string accNum, string ownID, string ownName,
                   double bal, string date, double overdraft = 5000.0)
        : Account(accNum, ownID, ownName, bal, date),
          overdraftLimit(overdraft) {}

    bool deposit(double amount) override;
    bool withdraw(double amount) override;

    string getType() const override       { return "Current"; }
    void displayDetails() const override;
    string toCSV() const override;

    double getOverdraftLimit() const { return overdraftLimit; }
};
