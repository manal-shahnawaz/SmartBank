#pragma once
#include <string>
#include <iostream>
#include "Colors.h"
using namespace std;

// ── Abstract Base Class ───────────────────────────────────────────────────────
class Person {
protected:
    string personID;
    string name;
    string email;
    string phone;
    string password;    // stored as simple hash
    string createdDate;

public:
    Person() {}
    Person(string id, string n, string e, string ph, string pass, string date)
        : personID(id), name(n), email(e), phone(ph), password(pass), createdDate(date) {}

    virtual ~Person() {}

    // Pure virtuals — every derived class MUST implement these
    virtual void displayInfo() const = 0;
    virtual string getRole() const = 0;
    virtual string toCSV() const = 0;

    // Common getters
    string getID()       const { return personID; }
    string getName()     const { return name; }
    string getEmail()    const { return email; }
    string getPhone()    const { return phone; }
    string getPassword() const { return password; }
    string getDate()     const { return createdDate; }

    // Common setters
    void setName(const string& n)     { name = n; }
    void setPhone(const string& ph)   { phone = ph; }
    void setPassword(const string& p) { password = p; }

    // Static utility
    static string hashPassword(const string& pass);
    bool verifyPassword(const string& inputPass) const;
};
