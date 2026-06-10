#pragma once
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iostream>
#include "Users.h"
#include "AccountTypes.h"
#include "Transaction.h"
using namespace std;

class FileHandler {
private:
    static string ACCOUNTS_FILE;
    static string USERS_FILE;
    static string TRANSACTIONS_FILE;

    static vector<string> splitCSV(const string& line);

public:
    static void saveUser(Person* p);
    static vector<Person*> loadAllUsers();
    static void rewriteUsers(const vector<Person*>& users);

    static void saveAccount(Account* acc);
    static vector<Account*> loadAllAccounts();
    static void rewriteAccounts(const vector<Account*>& accounts);

    static void saveTransaction(const Transaction* t);
    static void loadTransactionsForAccount(const string& accNum, TransactionHistory& history);

    static void initDataFiles();
    static bool fileExists(const string& path);
};
