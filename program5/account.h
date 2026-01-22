#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>
#include "fund.h"
#include "transaction.h"

class Account {
public:
    // Constructor
    Account(int accountID, const std::string& firstName,
            const std::string& lastName, int initialFundID);

    // Getters
    int GetID() const;
    std::string GetName() const;
    int GetBalance(int fundID) const;

    // Operations
    bool Deposit(int fundID, int amount);
    bool Withdraw(int fundID, int amount);
    bool Transfer(int fromFundID, Account* toAccount, int toFundID, int amount);

    // History
    void AddToHistory(Transaction* trans);
    void AddToFundHistory(int fundID, Transaction* trans);
    void DisplayHistory() const;
    void DisplayFundHistory(int fundID) const;
    void Display() const;
    void SetOpeningTransaction(Transaction* trans);

    // Comparison operators for BSTree
    bool operator<(const Account& other) const;
    bool operator>(const Account& other) const;
    bool operator==(const Account& other) const;

private:
    int accountID_;
    std::string firstName_;
    std::string lastName_;
    Fund funds_[10];
    std::vector<Transaction*> history_;
    Transaction* openingTransaction_;

    // Helper function to handle linked fund withdrawals
    bool WithdrawWithLinkedFund(int fundID, int amount);
};

#endif //ACCOUNT_H
