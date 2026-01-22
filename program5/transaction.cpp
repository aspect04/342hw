#include "transaction.h"

// Constructor for Open (O)
Transaction::Transaction(char type, int accountID, int fundID,
                         const std::string& firstName, const std::string& lastName)
    : type_(type), accountID_(accountID), fundID_(fundID), amount_(250),
      toAccountID_(-1), toFundID_(-1), firstName_(firstName),
      lastName_(lastName), success_(false) {}

// Constructor for Deposit (D) and Withdraw (W)
Transaction::Transaction(char type, int accountID, int fundID, int amount)
    : type_(type), accountID_(accountID), fundID_(fundID), amount_(amount),
      toAccountID_(-1), toFundID_(-1), firstName_(""), lastName_(""),
      success_(false) {}

// Constructor for Transfer (T)
Transaction::Transaction(char type, int fromAccountID, int fromFundID,
                         int toAccountID, int toFundID, int amount)
    : type_(type), accountID_(fromAccountID), fundID_(fromFundID),
      amount_(amount), toAccountID_(toAccountID), toFundID_(toFundID),
      firstName_(""), lastName_(""), success_(false) {}

// Constructor for History (H)
Transaction::Transaction(char type, int accountID)
    : type_(type), accountID_(accountID), fundID_(-1), amount_(0),
      toAccountID_(-1), toFundID_(-1), firstName_(""), lastName_(""),
      success_(false) {}

// Constructor for Fund History (F) - two parameters
Transaction::Transaction(char type, int accountID, int fundID)
    : type_(type), accountID_(accountID), fundID_(fundID), amount_(0),
      toAccountID_(-1), toFundID_(-1), firstName_(""), lastName_(""),
      success_(false) {
    // Only used for F transactions
}

// Getters
char Transaction::GetType() const { return type_; }
int Transaction::GetAccountID() const { return accountID_; }
int Transaction::GetFundID() const { return fundID_; }
int Transaction::GetAmount() const { return amount_; }
int Transaction::GetToAccountID() const { return toAccountID_; }
int Transaction::GetToFundID() const { return toFundID_; }
std::string Transaction::GetFirstName() const { return firstName_; }
std::string Transaction::GetLastName() const { return lastName_; }
bool Transaction::IsSuccess() const { return success_; }

// Setters
void Transaction::SetSuccess(bool success) { success_ = success; }

// Display
void Transaction::Display() const {
    std::cout << *this;
}

std::ostream& operator<<(std::ostream& os, const Transaction& trans) {
    os << trans.type_;

    switch (trans.type_) {
        case 'O':
            os << " " << trans.accountID_ << " " << trans.fundID_
               << " " << trans.firstName_ << " " << trans.lastName_;
            break;
        case 'D':
        case 'W':
            os << " " << trans.accountID_ << " " << trans.fundID_
               << " " << trans.amount_;
            if (!trans.success_) {
                os << " (Failed)";
            }
            break;
        case 'T':
            os << " " << trans.accountID_ << " " << trans.fundID_
               << " " << trans.toAccountID_ << " " << trans.toFundID_
               << " " << trans.amount_;
            if (!trans.success_) {
                os << " (Failed)";
            }
            break;
        case 'H':
            os << " " << trans.accountID_;
            break;
        case 'F':
            os << " " << trans.accountID_ << " " << trans.fundID_;
            break;
    }

    return os;
}
