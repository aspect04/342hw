#ifndef FUND_H
#define FUND_H

#include <string>
#include <vector>
#include "transaction.h"

class Fund {
public:
    // Constructor
    Fund();
    Fund(int fundID);

    // Getters
    int GetBalance() const;
    std::string GetName() const;
    int GetLinkedFundID() const;

    // Operations
    bool Deposit(int amount);
    bool Withdraw(int amount);

    // History
    void AddToHistory(Transaction* trans);
    void DisplayHistory() const;
    const std::vector<Transaction*>& GetHistory() const;

private:
    int fundID_;
    std::string name_;
    int balance_;
    std::vector<Transaction*> history_;

    // Helper function to set fund name based on ID
    void SetFundName(int fundID);
};

#endif //FUND_H
