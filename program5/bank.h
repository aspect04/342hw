#ifndef BANK_H
#define BANK_H

#include <string>
#include <queue>
#include "bstree.h"
#include "transaction.h"

class Bank {
public:
    // Constructor
    Bank();

    // Destructor
    ~Bank();

    // Phase 1: Read transactions from file into queue
    void ReadTransactions(const std::string& fileName);

    // Phase 2: Process all transactions in the queue
    void ProcessTransactions();

    // Phase 3: Display all accounts
    void DisplayAllAccounts() const;

private:
    BSTree accounts_;
    std::queue<Transaction*> transactionQueue_;

    // Helper functions for each transaction type
    void ExecuteOpen(Transaction* trans);
    void ExecuteDeposit(Transaction* trans);
    void ExecuteWithdraw(Transaction* trans);
    void ExecuteTransfer(Transaction* trans);
    void ExecuteHistory(Transaction* trans);
    void ExecuteFundHistory(Transaction* trans);

    // Helper to parse transaction from line
    Transaction* ParseTransaction(const std::string& line);

    // Helper to get linked fund ID
    int GetLinkedFundID(int fundID) const;
};

#endif //BANK_H
