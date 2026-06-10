#include "FileHandler.h"

// Static member definitions
string FileHandler::ACCOUNTS_FILE     = "data/accounts.csv";
string FileHandler::USERS_FILE        = "data/users.csv";
string FileHandler::TRANSACTIONS_FILE = "data/transactions.csv";

vector<string> FileHandler::splitCSV(const string& line) {
    vector<string> tokens;
    stringstream ss(line);
    string token;
    while (getline(ss, token, ',')) tokens.push_back(token);
    return tokens;
}

// ── Users ──────────────────────────────────────────────────────────────────────

void FileHandler::saveUser(Person* p) {
    ofstream file(USERS_FILE, ios::app);
    if (file.is_open()) {
        file << p->toCSV() << "\n";
        file.close();
    }
}

vector<Person*> FileHandler::loadAllUsers() {
    vector<Person*> users;
    ifstream file(USERS_FILE);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        auto t = splitCSV(line);
        if (t.size() < 7) continue;
        if (t[6] == "Customer") {
            users.push_back(new Customer(t[0], t[1], t[2], t[3], t[4], t[5]));
        } else if (t[6] == "Admin") {
            string level = (t.size() > 7) ? t[7] : "Staff";
            users.push_back(new Admin(t[0], t[1], t[2], t[3], t[4], t[5], level));
        }
    }
    return users;
}

void FileHandler::rewriteUsers(const vector<Person*>& users) {
    ofstream file(USERS_FILE, ios::trunc);
    for (auto u : users) file << u->toCSV() << "\n";
}

// ── Accounts ───────────────────────────────────────────────────────────────────

void FileHandler::saveAccount(Account* acc) {
    ofstream file(ACCOUNTS_FILE, ios::app);
    if (file.is_open()) {
        file << acc->toCSV() << "\n";
        file.close();
    }
}

vector<Account*> FileHandler::loadAllAccounts() {
    vector<Account*> accounts;
    ifstream file(ACCOUNTS_FILE);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        auto t = splitCSV(line);
        if (t.size() < 7) continue;
        string accNum    = t[0];
        string ownerID   = t[1];
        string ownerName = t[2];
        string type      = t[3];
        double balance   = stod(t[4]);
        bool   frozen    = (t[5] == "1");
        string date      = t[6];

        Account* acc = nullptr;
        if (type == "Savings") {
            double rate   = (t.size() > 7) ? stod(t[7]) : 0.05;
            double minBal = (t.size() > 8) ? stod(t[8]) : 1000.0;
            acc = new SavingsAccount(accNum, ownerID, ownerName, balance, date, rate, minBal);
        } else if (type == "Current") {
            double overdraft = (t.size() > 9) ? stod(t[9]) : 5000.0;
            acc = new CurrentAccount(accNum, ownerID, ownerName, balance, date, overdraft);
        }
        if (acc) {
            if (frozen) acc->freeze();
            accounts.push_back(acc);
        }
    }
    return accounts;
}

void FileHandler::rewriteAccounts(const vector<Account*>& accounts) {
    ofstream file(ACCOUNTS_FILE, ios::trunc);
    for (auto acc : accounts) file << acc->toCSV() << "\n";
}

// ── Transactions ───────────────────────────────────────────────────────────────

void FileHandler::saveTransaction(const Transaction* t) {
    ofstream file(TRANSACTIONS_FILE, ios::app);
    if (file.is_open()) {
        file << t->toCSV() << "\n";
        file.close();
    }
}

void FileHandler::loadTransactionsForAccount(const string& accNum, TransactionHistory& history) {
    ifstream file(TRANSACTIONS_FILE);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        auto tok = splitCSV(line);
        if (tok.size() < 8) continue;
        if (tok[1] != accNum) continue;
        Transaction* t = new Transaction(tok[0], tok[1], tok[2],
                                         stod(tok[3]), stod(tok[4]),
                                         tok[5], tok[6], tok[7]);
        history.addTransaction(t);
    }
}

// ── Helpers ────────────────────────────────────────────────────────────────────

void FileHandler::initDataFiles() {
    auto touch = [](const string& path) {
        ifstream check(path);
        if (!check.good()) {
            ofstream create(path);
            create.close();
        }
    };
    touch(ACCOUNTS_FILE);
    touch(USERS_FILE);
    touch(TRANSACTIONS_FILE);
}

bool FileHandler::fileExists(const string& path) {
    ifstream f(path);
    return f.good();
}
