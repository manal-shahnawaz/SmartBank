#pragma once
#include "Person.h"
#include "Account.h"
#include "AccountTypes.h"
#include <vector>
using namespace std;

// ── Customer ──────────────────────────────────────────────────────────────────
class Customer : public Person {
private:
    vector<Account*> accounts;

public:
    Customer() {}
    Customer(string id, string n, string e, string ph, string pass, string date)
        : Person(id, n, e, ph, pass, date) {}

    ~Customer();

    string getRole() const override { return "Customer"; }

    void     addAccount(Account* acc);
    Account* getAccount(const string& accNum) const;
    vector<Account*>& getAccounts();
    double   getTotalBalance() const;

    void   displayInfo() const override;
    string toCSV()       const override;
};


// ── Admin ─────────────────────────────────────────────────────────────────────
class Admin : public Person {
private:
    string adminLevel;  // "SuperAdmin" or "Staff"

public:
    Admin() {}
    Admin(string id, string n, string e, string ph, string pass, string date, string level = "Staff")
        : Person(id, n, e, ph, pass, date), adminLevel(level) {}

    string getRole()  const override { return "Admin"; }
    string getLevel() const          { return adminLevel; }

    void   displayInfo() const override;
    string toCSV()       const override;
};
