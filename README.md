# 🏦 SmartBank — Banking Management System

![C++](https://img.shields.io/badge/Language-C%2B%2B17-blue?style=flat&logo=cplusplus)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey?style=flat&logo=windows)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=flat)

> A fully functional console-based Banking Management System built in C++,
> designed to simulate real-world banking operations with secure user authentication,
> account management, and persistent data storage.

---

## 📌 Features

### 👤 User Management
- Secure Login & Registration system
- Separate roles for **Admin** and **Customer**
- Password-protected accounts

### 🏦 Account Operations
- Open new bank accounts (Savings / Current)
- View account details and balance
- Close or update existing accounts

### 💸 Transactions
- Deposit and Withdraw funds
- Transfer money between accounts
- View complete Transaction History

### 💾 Data Persistence
- All data saved in CSV files
- Data remains intact after program closes
- No database required

### 🎨 User Interface
- Colored console UI for better experience
- ASCII Art banner
- Clean and structured menu system

---

## 🛠️ Technologies Used

| Technology | Details |
|-----------|---------|
| Language | C++17 |
| Data Structures | Binary Search Tree (BST), Linked List, Stack |
| File Handling | CSV-based persistent storage |
| IDE | Visual Studio |
| Platform | Windows |

---

## 📂 Project Structure

```
SmartBank/
├── main.cpp          # Entry point
├── include/          # Header files (.h)
│   ├── Bank.h
│   ├── Account.h
│   ├── Transaction.h
│   ├── Users.h
│   ├── DSA.h
│   └── ...
├── src/              # Source files (.cpp)
│   ├── Bank.cpp
│   ├── Account.cpp
│   ├── Transaction.cpp
│   └── ...
└── data/             # CSV data files
    ├── users.csv
    ├── accounts.csv
    └── transactions.csv
```

---

## ▶️ How to Run

### Using G++
```bash
g++ -std=c++17 -I include main.cpp src/*.cpp -o SmartBank
./SmartBank
```

### Using Visual Studio
Open the project folder in Visual Studio and press **Ctrl + F5**

---

## 👩‍💻 Developed By

**Manal Shahnawaz**
Foundation for Advancement of Science and Technology (FAST)

[![LinkedIn](https://img.shields.io/badge/LinkedIn-Connect-blue?style=flat&logo=linkedin)](https://www.linkedin.com/in/manal-shahnawaz-2176193b3)
