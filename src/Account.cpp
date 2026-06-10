#include "Account.h"

void Account::displayBasic() const {
    Display::printLabel("Account No", accountNumber);
    Display::printLabel("Type",       getType());
    Display::printLabel("Owner",      ownerName);
    Display::printLabel("Balance",    to_string(balance) + " PKR");
    Display::printLabel("Status",     isFrozen ? "FROZEN" : "Active");
    Display::printLabel("Opened",     createdDate);
}
