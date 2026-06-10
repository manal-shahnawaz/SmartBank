#include "Person.h"

// Simple hash — sum of ASCII values (suitable for demo purposes)
string Person::hashPassword(const string& pass) {
    int h = 0;
    for (char c : pass) h = (h * 31 + c) % 100000;
    return to_string(h);
}

bool Person::verifyPassword(const string& inputPass) const {
    return password == hashPassword(inputPass);
}
