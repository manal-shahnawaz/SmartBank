#include "Users.h"

// ── Customer ──────────────────────────────────────────────────────────────────

Customer::~Customer() {
    for (auto acc : accounts) delete acc;
}

void Customer::addAccount(Account* acc) {
    accounts.push_back(acc);
}

Account* Customer::getAccount(const string& accNum) const {
    for (auto acc : accounts)
        if (acc->getAccountNumber() == accNum) return acc;
    return nullptr;
}

vector<Account*>& Customer::getAccounts() {
    return accounts;
}

double Customer::getTotalBalance() const {
    double total = 0;
    for (auto acc : accounts) total += acc->getBalance();
    return total;
}

void Customer::displayInfo() const {
    Display::printLine();
    cout << BOLD_GREEN << "  CUSTOMER PROFILE\n" << RESET;
    Display::printLine();
    Display::printLabel("ID",       personID);
    Display::printLabel("Name",     name);
    Display::printLabel("Email",    email);
    Display::printLabel("Phone",    phone);
    Display::printLabel("Since",    createdDate);
    Display::printLabel("Accounts", to_string(accounts.size()));
    Display::printLabel("Total Balance", to_string(getTotalBalance()) + " PKR");
    Display::printLine();

    if (!accounts.empty()) {
        cout << BOLD_CYAN << "  LINKED ACCOUNTS:\n" << RESET;
        for (auto acc : accounts) acc->displayBasic();
    }
}

string Customer::toCSV() const {
    return personID + "," + name + "," + email + "," + phone + "," +
           password + "," + createdDate + ",Customer";
}

// ── Admin ─────────────────────────────────────────────────────────────────────

void Admin::displayInfo() const {
    Display::printLine();
    cout << BOLD_MAGENTA << "  ADMIN PROFILE\n" << RESET;
    Display::printLine();
    Display::printLabel("ID",    personID);
    Display::printLabel("Name",  name);
    Display::printLabel("Email", email);
    Display::printLabel("Level", adminLevel);
    Display::printLine();
}

string Admin::toCSV() const {
    return personID + "," + name + "," + email + "," + phone + "," +
           password + "," + createdDate + ",Admin," + adminLevel;
}
