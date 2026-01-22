#include <iostream>
#include "bank.h"

int main(int argc, char* argv[]) {
    // Check command line arguments
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }

    // Create bank
    Bank bank;

    // Phase 1: Read transactions from file into queue
    bank.ReadTransactions(argv[1]);

    // Phase 2: Process all transactions in the queue
    bank.ProcessTransactions();

    // Phase 3: Display all accounts and final balances
    bank.DisplayAllAccounts();

    return 0;
}