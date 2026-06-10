#include "AccountTypes.h"

// ── SavingsAccount ────────────────────────────────────────────────────────────

bool SavingsAccount::deposit(double amount) {
    if (isFrozen) {
        Display::printError("Account is frozen. Cannot deposit.");
        return false;
    }
    if (amount <= 0) {
        Display::printError("Deposit amount must be positive.");
        return false;
    }
    balance += amount;
    Display::printSuccess("Deposited " + to_string(amount) + " PKR. New balance: " + to_string(balance) + " PKR");
    return true;
}

bool SavingsAccount::withdraw(double amount) {
    if (isFrozen) {
        Display::printError("Account is frozen. Cannot withdraw.");
        return false;
    }
    if (amount <= 0) {
        Display::printError("Amount must be positive.");
        return false;
    }
    if (balance - amount < minBalance) {
        Display::printError("Cannot withdraw — minimum balance of " + to_string(minBalance) + " PKR must be maintained.");
        return false;
    }
    balance -= amount;
    Display::printSuccess("Withdrew " + to_string(amount) + " PKR. New balance: " + to_string(balance) + " PKR");
    return true;
}

void SavingsAccount::applyInterest() {
    double interest = balance * interestRate;
    balance += interest;
    Display::printSuccess("Interest applied: +" + to_string(interest) + " PKR");
}

void SavingsAccount::displayDetails() const {
    Display::printLine();
    cout << BOLD_GREEN << "  SAVINGS ACCOUNT DETAILS\n" << RESET;
    displayBasic();
    Display::printLabel("Interest Rate", to_string(interestRate * 100) + "%");
    Display::printLabel("Min Balance",   to_string(minBalance) + " PKR");
    Display::printLine();
}

string SavingsAccount::toCSV() const {
    return accountNumber + "," + ownerID + "," + ownerName + "," +
           getType() + "," + to_string(balance) + "," +
           (isFrozen ? "1" : "0") + "," + createdDate + "," +
           to_string(interestRate) + "," + to_string(minBalance) + ",0";
}

// ── CurrentAccount ────────────────────────────────────────────────────────────

bool CurrentAccount::deposit(double amount) {
    if (isFrozen) {
        Display::printError("Account is frozen. Cannot deposit.");
        return false;
    }
    if (amount <= 0) {
        Display::printError("Deposit amount must be positive.");
        return false;
    }
    balance += amount;
    Display::printSuccess("Deposited " + to_string(amount) + " PKR. New balance: " + to_string(balance) + " PKR");
    return true;
}

bool CurrentAccount::withdraw(double amount) {
    if (isFrozen) {
        Display::printError("Account is frozen. Cannot withdraw.");
        return false;
    }
    if (amount <= 0) {
        Display::printError("Amount must be positive.");
        return false;
    }
    if (balance - amount < -overdraftLimit) {
        Display::printError("Overdraft limit of " + to_string(overdraftLimit) + " PKR exceeded.");
        return false;
    }
    balance -= amount;
    if (balance < 0)
        Display::printWarning("Account is in overdraft. Balance: " + to_string(balance) + " PKR");
    else
        Display::printSuccess("Withdrew " + to_string(amount) + " PKR. New balance: " + to_string(balance) + " PKR");
    return true;
}

void CurrentAccount::displayDetails() const {
    Display::printLine();
    cout << BOLD_BLUE << "  CURRENT ACCOUNT DETAILS\n" << RESET;
    displayBasic();
    Display::printLabel("Overdraft Limit", to_string(overdraftLimit) + " PKR");
    Display::printLine();
}

string CurrentAccount::toCSV() const {
    return accountNumber + "," + ownerID + "," + ownerName + "," +
           getType() + "," + to_string(balance) + "," +
           (isFrozen ? "1" : "0") + "," + createdDate + "," +
           "0,0," + to_string(overdraftLimit);
}
