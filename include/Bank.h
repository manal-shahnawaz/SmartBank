#pragma once
#include <vector>
#include <ctime>
#include <iomanip>
#include <limits>
#include <sstream>
#include "Users.h"
#include "AccountBST.h"
#include "DSA.h"
#include "FileHandler.h"
using namespace std;

class Bank {
private:
    vector<Person*>   users;
    AccountBST        accountTree;
    TransactionStack  undoStack;
    TransferQueue     transferQueue;
    int               txCounter;
    int               accCounter;
    int               userCounter;

    // Utility
    string getCurrentDateTime();
    string generateTxID();
    string generateAccID();
    string generateUID();

    Person*   findUserByEmail(const string& email);
    Customer* findCustomerByID(const string& id);

    void loadData();
    void recordTransaction(Account* acc, const string& type, double amount,
                           const string& target, bool success);

    // Auth
    Customer* customerSignup();
    Person*   login();

    // Customer Operations
    void openNewAccount(Customer* c);
    void depositMenu(Customer* c);
    void withdrawMenu(Customer* c);
    void transferMenu(Customer* c);
    void viewHistoryMenu(Customer* c);

    // Admin Operations
    void adminViewAll();
    void adminFreezeToggle(bool freeze);
    void adminUndoTransaction();
    void adminGenerateReport();

    // Menus
    void customerMenu(Customer* c);
    void adminMenu(Admin* a);

public:
    Bank();
    ~Bank();
    void run();
};
