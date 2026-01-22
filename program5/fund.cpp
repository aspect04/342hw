#include "fund.h"
#include <iostream>

// Default constructor
Fund::Fund() : fundID_(0), name_(""), balance_(0) {
    SetFundName(0);
}

// Constructor with fund ID
Fund::Fund(int fundID) : fundID_(fundID), name_(""), balance_(0) {
    SetFundName(fundID);
}

// Set fund name based on ID
void Fund::SetFundName(int fundID) {
    switch (fundID) {
        case 0: name_ = "Money Market"; break;
        case 1: name_ = "Prime Money Market"; break;
        case 2: name_ = "Long-Term Bond"; break;
        case 3: name_ = "Short-Term Bond"; break;
        case 4: name_ = "S+P Index Fund"; break;
        case 5: name_ = "Value Fund"; break;
        case 6: name_ = "Growth Equity Fund"; break;
        case 7: name_ = "Growth Index Fund"; break;
        case 8: name_ = "Crypto ETF"; break;
        case 9: name_ = "Precious Metals ETF"; break;
        default: name_ = "Unknown Fund"; break;
    }
}

// Getters
int Fund::GetBalance() const {
    return balance_;
}

std::string Fund::GetName() const {
    return name_;
}

int Fund::GetLinkedFundID() const {
    // Money Market (0) links with Prime Money Market (1)
    // Long-Term Bond (2) links with Short-Term Bond (3)
    if (fundID_ == 0) return 1;
    if (fundID_ == 1) return 0;
    if (fundID_ == 2) return 3;
    if (fundID_ == 3) return 2;
    return -1; // No linked fund
}

// Deposit money into fund
bool Fund::Deposit(int amount) {
    if (amount < 0) {
        return false;
    }
    balance_ += amount;
    return true;
}

// Withdraw money from fund
bool Fund::Withdraw(int amount) {
    if (amount < 0 || amount > balance_) {
        return false;
    }
    balance_ -= amount;
    return true;
}

// Add transaction to history
void Fund::AddToHistory(Transaction* trans) {
    history_.push_back(trans);
}

// Display fund transaction history
void Fund::DisplayHistory() const {
    // Only display if there are transactions
    if (history_.empty()) {
        return;
    }

    std::cout << name_ << ": $" << balance_ << std::endl;
    for (const auto& trans : history_) {
        std::cout << "  " << *trans << std::endl;
    }
}

// Get transaction history
const std::vector<Transaction*>& Fund::GetHistory() const {
    return history_;
}
