#include "Bank.h"

// ── Utility ────────────────────────────────────────────────────────────────────

string Bank::getCurrentDateTime() {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

string Bank::generateTxID()  { return "TX"  + to_string(++txCounter); }
string Bank::generateAccID() { return "ACC" + to_string(1000 + ++accCounter); }
string Bank::generateUID()   { return "USR" + to_string(100  + ++userCounter); }

Person* Bank::findUserByEmail(const string& email) {
    for (auto u : users)
        if (u->getEmail() == email) return u;
    return nullptr;
}

Customer* Bank::findCustomerByID(const string& id) {
    for (auto u : users)
        if (u->getID() == id && u->getRole() == "Customer")
            return dynamic_cast<Customer*>(u);
    return nullptr;
}

void Bank::loadData() {
    users = FileHandler::loadAllUsers();
    userCounter = users.size();

    vector<Account*> accounts = FileHandler::loadAllAccounts();
    accCounter = accounts.size();
    for (auto acc : accounts) {
        accountTree.insert(acc->getAccountNumber(), acc);
        Customer* c = findCustomerByID(acc->getOwnerID());
        if (c) c->addAccount(acc);
        FileHandler::loadTransactionsForAccount(acc->getAccountNumber(), acc->getHistory());
    }
    txCounter = 0;
}

void Bank::recordTransaction(Account* acc, const string& type, double amount,
                              const string& target, bool success) {
    Transaction* t = new Transaction(
        generateTxID(), acc->getAccountNumber(), type, amount,
        acc->getBalance(), target, getCurrentDateTime(),
        success ? "Success" : "Failed"
    );
    acc->addToHistory(t);
    undoStack.push(t);
    Transaction fileCopy = *t;
    FileHandler::saveTransaction(&fileCopy);
}

// ── Signup / Login ─────────────────────────────────────────────────────────────

Customer* Bank::customerSignup() {
    Display::printHeader("CREATE NEW ACCOUNT");
    string name, email, phone, pass;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << BOLD_WHITE << "  Name       : " << RESET; getline(cin, name);
    cout << BOLD_WHITE << "  Email      : " << RESET; getline(cin, email);
    cout << BOLD_WHITE << "  Phone      : " << RESET; getline(cin, phone);
    cout << BOLD_WHITE << "  Password   : " << RESET; getline(cin, pass);

    if (findUserByEmail(email)) {
        Display::printError("Email already registered.");
        return nullptr;
    }

    Customer* c = new Customer(generateUID(), name, email, phone,
                               Person::hashPassword(pass), getCurrentDateTime());
    users.push_back(c);
    FileHandler::saveUser(c);
    Display::printSuccess("Account created! Welcome, " + name + "!");
    return c;
}

Person* Bank::login() {
    Display::printHeader("LOGIN");
    string email, pass;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << BOLD_WHITE << "  Email    : " << RESET; getline(cin, email);
    cout << BOLD_WHITE << "  Password : " << RESET; getline(cin, pass);

    Person* p = findUserByEmail(email);
    if (!p || !p->verifyPassword(pass)) {
        Display::printError("Invalid email or password.");
        return nullptr;
    }
    Display::printSuccess("Welcome back, " + p->getName() + "!");
    return p;
}

// ── Customer Operations ────────────────────────────────────────────────────────

void Bank::openNewAccount(Customer* c) {
    Display::printHeader("OPEN NEW ACCOUNT");
    cout << BOLD_WHITE << "  Account Type:\n" << RESET;
    cout << "  " << CYAN << "[1]" << RESET << " Savings Account (5% interest, min Rs.1000)\n";
    cout << "  " << CYAN << "[2]" << RESET << " Current Account (Rs.5000 overdraft)\n";
    cout << BOLD_WHITE << "  Choice: " << RESET;
    int ch; cin >> ch;

    string accNum = generateAccID();
    double initial;
    cout << BOLD_WHITE << "  Initial Deposit (PKR): " << RESET;
    cin >> initial;

    Account* acc = nullptr;
    if (ch == 1) {
        acc = new SavingsAccount(accNum, c->getID(), c->getName(), initial, getCurrentDateTime());
        Display::printSuccess("Savings Account " + accNum + " opened!");
    } else if (ch == 2) {
        acc = new CurrentAccount(accNum, c->getID(), c->getName(), initial, getCurrentDateTime());
        Display::printSuccess("Current Account " + accNum + " opened!");
    } else {
        Display::printError("Invalid choice.");
        return;
    }

    c->addAccount(acc);
    accountTree.insert(accNum, acc);
    FileHandler::saveAccount(acc);
    recordTransaction(acc, "Deposit", initial, "", true);
}

void Bank::depositMenu(Customer* c) {
    Display::printHeader("DEPOSIT");
    if (c->getAccounts().empty()) { Display::printError("No accounts found."); return; }
    cout << BOLD_WHITE << "  Account Number: " << RESET;
    string accNum; cin >> accNum;
    Account* acc = accountTree.search(accNum);
    if (!acc || acc->getOwnerID() != c->getID()) { Display::printError("Account not found."); return; }
    cout << BOLD_WHITE << "  Amount (PKR): " << RESET;
    double amt; cin >> amt;
    bool ok = acc->deposit(amt);
    recordTransaction(acc, "Deposit", amt, "", ok);
    vector<Account*> all = accountTree.getAllSorted();
    FileHandler::rewriteAccounts(all);
}

void Bank::withdrawMenu(Customer* c) {
    Display::printHeader("WITHDRAW");
    if (c->getAccounts().empty()) { Display::printError("No accounts found."); return; }
    cout << BOLD_WHITE << "  Account Number: " << RESET;
    string accNum; cin >> accNum;
    Account* acc = accountTree.search(accNum);
    if (!acc || acc->getOwnerID() != c->getID()) { Display::printError("Account not found."); return; }
    cout << BOLD_WHITE << "  Amount (PKR): " << RESET;
    double amt; cin >> amt;
    bool ok = acc->withdraw(amt);
    recordTransaction(acc, "Withdraw", amt, "", ok);
    vector<Account*> all = accountTree.getAllSorted();
    FileHandler::rewriteAccounts(all);
}

void Bank::transferMenu(Customer* c) {
    Display::printHeader("TRANSFER FUNDS");
    cout << BOLD_WHITE << "  Your Account Number : " << RESET;
    string fromNum; cin >> fromNum;
    Account* from = accountTree.search(fromNum);
    if (!from || from->getOwnerID() != c->getID()) { Display::printError("Source account not found."); return; }

    cout << BOLD_WHITE << "  Target Account Number: " << RESET;
    string toNum; cin >> toNum;
    Account* to = accountTree.search(toNum);
    if (!to) { Display::printError("Target account not found."); return; }

    cout << BOLD_WHITE << "  Amount (PKR): " << RESET;
    double amt; cin >> amt;

    bool ok = from->withdraw(amt);
    if (ok) {
        to->deposit(amt);
        Display::printSuccess("Transfer of " + to_string(amt) + " PKR to " + toNum + " successful!");
        recordTransaction(from, "Transfer", amt, toNum,   true);
        recordTransaction(to,   "Transfer", amt, fromNum, true);
    } else {
        recordTransaction(from, "Transfer", amt, toNum, false);
    }
    vector<Account*> all = accountTree.getAllSorted();
    FileHandler::rewriteAccounts(all);
}

void Bank::viewHistoryMenu(Customer* c) {
    Display::printHeader("TRANSACTION HISTORY");
    cout << BOLD_WHITE << "  Account Number: " << RESET;
    string accNum; cin >> accNum;
    Account* acc = accountTree.search(accNum);
    if (!acc || acc->getOwnerID() != c->getID()) { Display::printError("Account not found."); return; }
    acc->showHistory();
}

// ── Admin Operations ───────────────────────────────────────────────────────────

void Bank::adminViewAll() {
    Display::printHeader("ALL ACCOUNTS");
    vector<Account*> all = accountTree.getAllSorted();
    if (all.empty()) { Display::printWarning("No accounts in system."); return; }
    for (auto acc : all) { acc->displayBasic(); Display::printLine('-', 40); }
    cout << BOLD_CYAN << "\n  Total Accounts: " << all.size() << RESET << "\n";
}

void Bank::adminFreezeToggle(bool freeze) {
    string action = freeze ? "FREEZE" : "UNFREEZE";
    Display::printHeader(action + " ACCOUNT");
    cout << BOLD_WHITE << "  Account Number: " << RESET;
    string accNum; cin >> accNum;
    Account* acc = accountTree.search(accNum);
    if (!acc) { Display::printError("Account not found."); return; }
    freeze ? acc->freeze() : acc->unfreeze();
    Display::printSuccess("Account " + accNum + " " + (freeze ? "frozen" : "unfrozen") + ".");
    vector<Account*> all = accountTree.getAllSorted();
    FileHandler::rewriteAccounts(all);
}

void Bank::adminUndoTransaction() {
    Display::printHeader("UNDO LAST TRANSACTION");
    if (undoStack.isEmpty()) { Display::printWarning("Nothing to undo."); return; }
    Transaction* t = undoStack.pop();
    cout << BOLD_YELLOW << "  Last transaction popped from undo stack:\n" << RESET;
    t->display();
    Display::printInfo("Note: Undo reversal logic can be extended as needed.");
    delete t;
}

void Bank::adminGenerateReport() {
    Display::printHeader("SYSTEM REPORT");
    vector<Account*> all = accountTree.getAllSorted();
    double totalBalance = 0;
    int savings = 0, current = 0, frozen = 0;
    for (auto acc : all) {
        totalBalance += acc->getBalance();
        if (acc->getType() == "Savings") savings++;
        else current++;
        if (acc->getFrozen()) frozen++;
    }
    Display::printLabel("Total Accounts",   to_string(all.size()));
    Display::printLabel("Savings Accounts", to_string(savings));
    Display::printLabel("Current Accounts", to_string(current));
    Display::printLabel("Frozen Accounts",  to_string(frozen));
    Display::printLabel("Total Balance",    to_string(totalBalance) + " PKR");
    Display::printLabel("Registered Users", to_string(users.size()));
    Display::printLine();
}

// ── Menus ──────────────────────────────────────────────────────────────────────

void Bank::customerMenu(Customer* c) {
    int ch;
    do {
        Display::printHeader("CUSTOMER DASHBOARD — " + c->getName());
        Display::printMenu("What would you like to do?", {
            "View My Profile",
            "Open New Account",
            "Deposit",
            "Withdraw",
            "Transfer Funds",
            "Transaction History"
        });
        cin >> ch;
        switch (ch) {
            case 1: c->displayInfo();      Display::pressEnter(); break;
            case 2: openNewAccount(c);     Display::pressEnter(); break;
            case 3: depositMenu(c);        Display::pressEnter(); break;
            case 4: withdrawMenu(c);       Display::pressEnter(); break;
            case 5: transferMenu(c);       Display::pressEnter(); break;
            case 6: viewHistoryMenu(c);    Display::pressEnter(); break;
            case 0: Display::printInfo("Logging out..."); break;
            default: Display::printError("Invalid option.");
        }
    } while (ch != 0);
}

void Bank::adminMenu(Admin* a) {
    int ch;
    do {
        Display::printHeader("ADMIN PANEL — " + a->getName());
        Display::printMenu("Admin Controls", {
            "View All Accounts",
            "Freeze Account",
            "Unfreeze Account",
            "Undo Last Transaction",
            "System Report",
            "View Pending Transfers"
        });
        cin >> ch;
        switch (ch) {
            case 1: adminViewAll();             Display::pressEnter(); break;
            case 2: adminFreezeToggle(true);    Display::pressEnter(); break;
            case 3: adminFreezeToggle(false);   Display::pressEnter(); break;
            case 4: adminUndoTransaction();     Display::pressEnter(); break;
            case 5: adminGenerateReport();      Display::pressEnter(); break;
            case 6: transferQueue.displayAll(); Display::pressEnter(); break;
            case 0: Display::printInfo("Logging out..."); break;
            default: Display::printError("Invalid option.");
        }
    } while (ch != 0);
}

// ── Constructor / Destructor ───────────────────────────────────────────────────

Bank::Bank() : txCounter(0), accCounter(0), userCounter(0) {
    FileHandler::initDataFiles();
    loadData();

    if (users.empty()) {
        Admin* defaultAdmin = new Admin("USR001", "Super Admin", "admin@smartbank.pk",
                                        "0300-0000000", Person::hashPassword("admin123"),
                                        getCurrentDateTime(), "SuperAdmin");
        users.push_back(defaultAdmin);
        FileHandler::saveUser(defaultAdmin);
    }
}

Bank::~Bank() {
    for (auto u : users) delete u;
}

// ── Run ────────────────────────────────────────────────────────────────────────

void Bank::run() {
    Display::printBanner();
    cout << "\n";
    string dummy;
    getline(cin, dummy);

    int ch;
    do {
        Display::printHeader("SMART BANK — MAIN MENU");
        Display::printMenu("Choose an option", {
            "Login",
            "Register as New Customer"
        });
        cin >> ch;

        if (ch == 1) {
            Person* p = login();
            if (p) {
                if (p->getRole() == "Customer")
                    customerMenu(dynamic_cast<Customer*>(p));
                else if (p->getRole() == "Admin")
                    adminMenu(dynamic_cast<Admin*>(p));
            }
            Display::pressEnter();
        } else if (ch == 2) {
            Customer* c = customerSignup();
            if (c) customerMenu(c);
            Display::pressEnter();
        }
    } while (ch != 0);

    cout << BOLD_CYAN << "\n  Thank you for using Smart Bank. Goodbye!\n\n" << RESET;
}
