#include "account.h"
#include <iostream>
#include <iomanip>

// Constructor
Account::Account(int accountID, const std::string& firstName,
                 const std::string& lastName, int initialFundID)
    : accountID_(accountID), firstName_(firstName), lastName_(lastName),
      openingTransaction_(nullptr) {

    // Initialize all 10 funds
    for (int i = 0; i < 10; i++) {
        funds_[i] = Fund(i);
    }

    // Deposit initial $250 into the specified fund
    if (initialFundID >= 0 && initialFundID < 10) {
        funds_[initialFundID].Deposit(250);
    }
}

// Getters
int Account::GetID() const {
    return accountID_;
}

std::string Account::GetName() const {
    return firstName_ + " " + lastName_;
}

int Account::GetBalance(int fundID) const {
    if (fundID < 0 || fundID >= 10) {
        return -1;
    }
    return funds_[fundID].GetBalance();
}

// Deposit into fund
bool Account::Deposit(int fundID, int amount) {
    if (fundID < 0 || fundID >= 10 || amount < 0) {
        return false;
    }
    return funds_[fundID].Deposit(amount);
}

// Withdraw from fund
bool Account::Withdraw(int fundID, int amount) {
    if (fundID < 0 || fundID >= 10 || amount < 0) {
        return false;
    }

    // Try withdrawing from the requested fund
    if (funds_[fundID].GetBalance() >= amount) {
        return funds_[fundID].Withdraw(amount);
    }

    // If insufficient funds, try using linked fund
    return WithdrawWithLinkedFund(fundID, amount);
}

// Helper function to handle linked fund withdrawals
bool Account::WithdrawWithLinkedFund(int fundID, int amount) {
    int linkedFundID = funds_[fundID].GetLinkedFundID();

    // No linked fund
    if (linkedFundID == -1) {
        return false;
    }

    int currentBalance = funds_[fundID].GetBalance();
    int linkedBalance = funds_[linkedFundID].GetBalance();
    int totalBalance = currentBalance + linkedBalance;

    // Not enough even with linked fund
    if (totalBalance < amount) {
        return false;
    }

    // Withdraw what we can from current fund
    if (currentBalance > 0) {
        funds_[fundID].Withdraw(currentBalance);
    }

    // Withdraw remainder from linked fund
    int remainingAmount = amount - currentBalance;
    return funds_[linkedFundID].Withdraw(remainingAmount);
}

// Transfer between funds
bool Account::Transfer(int fromFundID, Account* toAccount, int toFundID, int amount) {
    if (fromFundID < 0 || fromFundID >= 10 || toFundID < 0 || toFundID >= 10) {
        return false;
    }

    if (amount < 0 || toAccount == nullptr) {
        return false;
    }

    // Special case: transferring between linked funds of same account
    // In this case, don't use linked fund assistance
    if (this == toAccount) {
        int linkedFundID = funds_[fromFundID].GetLinkedFundID();
        if (linkedFundID == toFundID) {
            // Direct transfer between linked funds - must have enough in source fund
            if (funds_[fromFundID].GetBalance() < amount) {
                return false;
            }
            if (!funds_[fromFundID].Withdraw(amount)) {
                return false;
            }
            funds_[toFundID].Deposit(amount);
            return true;
        }
    }

    // Regular transfer - can use linked funds
    if (!Withdraw(fromFundID, amount)) {
        return false;
    }

    toAccount->Deposit(toFundID, amount);
    return true;
}

// Add transaction to history
void Account::AddToHistory(Transaction* trans) {
    history_.push_back(trans);
}

// Add transaction to a specific fund's history
void Account::AddToFundHistory(int fundID, Transaction* trans) {
    if (fundID >= 0 && fundID < 10) {
        funds_[fundID].AddToHistory(trans);
    }
}

// Set opening transaction
void Account::SetOpeningTransaction(Transaction* trans) {
    openingTransaction_ = trans;
}

// Display complete account history
void Account::DisplayHistory() const {
    std::cout << "Transaction History for " << GetName()
              << " (by fund)" << std::endl;

    // Display opening transaction if available
    if (openingTransaction_ != nullptr) {
        std::cout << " Opening trans: " << *openingTransaction_ << std::endl;
    }

    // Only display funds that have transactions
    for (int i = 0; i < 10; i++) {
        funds_[i].DisplayHistory();
    }

    std::cout << std::endl;  // Blank line after history
}

// Display history for a specific fund
void Account::DisplayFundHistory(int fundID) const {
    if (fundID < 0 || fundID >= 10) {
        std::cerr << "ERROR: Invalid fund ID " << fundID << std::endl;
        return;
    }

    std::cout << "Transaction History for " << GetName()
              << " " << funds_[fundID].GetName() << ": $"
              << funds_[fundID].GetBalance() << std::endl;

    // Display only the transactions, not the fund header again
    const std::vector<Transaction*>& history = funds_[fundID].GetHistory();
    for (const auto& trans : history) {
        std::cout << "  " << *trans << std::endl;
    }

    std::cout << std::endl;  // Blank line after fund history
}

// Display account summary
void Account::Display() const {
    std::cout << GetName() << " Account ID: " << accountID_ << std::endl;

    for (int i = 0; i < 10; i++) {
        std::cout << "    " << funds_[i].GetName() << ": $"
                  << funds_[i].GetBalance() << std::endl;
    }
}

// Comparison operators for BSTree
bool Account::operator<(const Account& other) const {
    return accountID_ < other.accountID_;
}

bool Account::operator>(const Account& other) const {
    return accountID_ > other.accountID_;
}

bool Account::operator==(const Account& other) const {
    return accountID_ == other.accountID_;
}
