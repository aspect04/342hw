#include "bank.h"
#include "account.h"
#include <fstream>
#include <sstream>
#include <iostream>

// Constructor
Bank::Bank() {}

// Destructor
Bank::~Bank() {
    // Clean up remaining transactions in queue
    while (!transactionQueue_.empty()) {
        delete transactionQueue_.front();
        transactionQueue_.pop();
    }
}

// Phase 1: Read transactions from file
void Bank::ReadTransactions(const std::string& fileName) {
    std::ifstream inFile(fileName);
    if (!inFile) {
        std::cerr << "ERROR: Could not open file " << fileName << std::endl;
        return;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;
        Transaction* trans = ParseTransaction(line);
        if (trans != nullptr) {
            transactionQueue_.push(trans);
        }
    }

    inFile.close();
}

// Parse a transaction from a line
Transaction* Bank::ParseTransaction(const std::string& line) {
    std::istringstream iss(line);
    char type;
    iss >> type;

    switch (type) {
        case 'O': {
            int accountID, fundID;
            std::string firstName, lastName;
            iss >> accountID >> fundID >> firstName >> lastName;
            return new Transaction(type, accountID, fundID, firstName, lastName);
        }
        case 'D':
        case 'W': {
            int accountID, fundID, amount;
            iss >> accountID >> fundID >> amount;
            return new Transaction(type, accountID, fundID, amount);
        }
        case 'T': {
            int fromAccountID, fromFundID, toAccountID, toFundID, amount;
            iss >> fromAccountID >> fromFundID >> toAccountID >> toFundID >> amount;
            return new Transaction(type, fromAccountID, fromFundID, toAccountID, toFundID, amount);
        }
        case 'H': {
            int accountID;
            iss >> accountID;
            return new Transaction(type, accountID);
        }
        case 'F': {
            int accountID, fundID;
            iss >> accountID >> fundID;
            return new Transaction(type, accountID, fundID);
        }
        default:
            std::cerr << "ERROR: Unknown transaction type " << type << std::endl;
            return nullptr;
    }
}

// Phase 2: Process all transactions
void Bank::ProcessTransactions() {
    while (!transactionQueue_.empty()) {
        Transaction* trans = transactionQueue_.front();
        transactionQueue_.pop();

        switch (trans->GetType()) {
            case 'O':
                ExecuteOpen(trans);
                break;
            case 'D':
                ExecuteDeposit(trans);
                break;
            case 'W':
                ExecuteWithdraw(trans);
                break;
            case 'T':
                ExecuteTransfer(trans);
                break;
            case 'H':
                ExecuteHistory(trans);
                delete trans;  // Don't store H transactions
                continue;
            case 'F':
                ExecuteFundHistory(trans);
                delete trans;  // Don't store F transactions
                continue;
        }
    }
}

// Execute Open transaction
void Bank::ExecuteOpen(Transaction* trans) {
    int accountID = trans->GetAccountID();
    int fundID = trans->GetFundID();

    // Check if account already exists
    Account* existing = nullptr;
    if (accounts_.Retrieve(accountID, existing)) {
        std::cerr << "ERROR: Account " << accountID << " is already open. Transaction refused." << std::endl;
        trans->SetSuccess(false);
        delete trans;
        return;
    }

    // Validate fund ID
    if (fundID < 0 || fundID >= 10) {
        std::cerr << "ERROR: Invalid fund ID " << fundID << ". Transaction refused." << std::endl;
        trans->SetSuccess(false);
        delete trans;
        return;
    }

    // Create new account
    // input format: "O accountID fundID lastName firstName"
    // We store lastName as firstName and firstName as lastName for proper display
    Account* newAccount = new Account(accountID, trans->GetLastName(),
                                      trans->GetFirstName(), fundID);
    accounts_.Insert(newAccount);
    newAccount->SetOpeningTransaction(trans);
    trans->SetSuccess(true);
}

// Execute Deposit transaction
void Bank::ExecuteDeposit(Transaction* trans) {
    int accountID = trans->GetAccountID();
    int fundID = trans->GetFundID();
    int amount = trans->GetAmount();

    // Retrieve account
    Account* account = nullptr;
    if (!accounts_.Retrieve(accountID, account)) {
        std::cerr << "ERROR: Account " << accountID << " not found. Transaction refused." << std::endl;
        trans->SetSuccess(false);
        delete trans;
        return;
    }

    // Validate fund ID
    if (fundID < 0 || fundID >= 10) {
        std::cerr << "ERROR: Invalid fund ID " << fundID << ". Transaction refused." << std::endl;
        trans->SetSuccess(false);
        delete trans;
        return;
    }

    // Execute deposit
    if (account->Deposit(fundID, amount)) {
        trans->SetSuccess(true);
        account->AddToHistory(trans);
        account->AddToFundHistory(fundID, trans);
    } else {
        std::cerr << "ERROR: Deposit failed for account " << accountID << " fund " << fundID << std::endl;
        trans->SetSuccess(false);
        delete trans;
    }
}

// Execute Withdraw transaction
void Bank::ExecuteWithdraw(Transaction* trans) {
    int accountID = trans->GetAccountID();
    int fundID = trans->GetFundID();
    int amount = trans->GetAmount();

    // Retrieve account
    Account* account = nullptr;
    if (!accounts_.Retrieve(accountID, account)) {
        std::cerr << "ERROR: Account " << accountID << " not found. Transaction refused." << std::endl;
        trans->SetSuccess(false);
        delete trans;
        return;
    }

    // Validate fund ID
    if (fundID < 0 || fundID >= 10) {
        std::cerr << "ERROR: Invalid fund ID " << fundID << ". Transaction refused." << std::endl;
        trans->SetSuccess(false);
        delete trans;
        return;
    }

    // Check if we need to use linked funds
    int currentBalance = account->GetBalance(fundID);

    if (currentBalance >= amount) {
        // Simple case: enough funds in the requested fund
        if (account->Withdraw(fundID, amount)) {
            trans->SetSuccess(true);
            account->AddToHistory(trans);
            account->AddToFundHistory(fundID, trans);
        } else {
            std::cerr << "ERROR: Withdrawal failed for account " << accountID << " fund " << fundID << std::endl;
            trans->SetSuccess(false);
            delete trans;
        }
    } else {
        // Check if linked funds can cover it
        int linkedFundID = GetLinkedFundID(fundID);
        if (linkedFundID != -1) {
            int linkedBalance = account->GetBalance(linkedFundID);
            int totalBalance = currentBalance + linkedBalance;

            if (totalBalance >= amount) {
                // Withdraw from both funds
                // Create separate transactions for each fund
                Transaction* trans1 = new Transaction('W', accountID, fundID, currentBalance);
                Transaction* trans2 = new Transaction('W', accountID, linkedFundID, amount - currentBalance);

                account->Withdraw(fundID, amount);  // This handles the actual withdrawal

                trans1->SetSuccess(true);
                trans2->SetSuccess(true);
                account->AddToHistory(trans1);
                account->AddToHistory(trans2);
                account->AddToFundHistory(fundID, trans1);
                account->AddToFundHistory(linkedFundID, trans2);

                delete trans;  // Delete the original transaction
                return;
            }
        }

        // Not enough funds even with linked fund
        std::cerr << "ERROR: Not enough funds to withdraw " << amount
                  << " from " << account->GetName() << " fund " << fundID << std::endl;
        trans->SetSuccess(false);
        account->AddToHistory(trans);
        account->AddToFundHistory(fundID, trans);
    }
}

// Execute Transfer transaction
void Bank::ExecuteTransfer(Transaction* trans) {
    int fromAccountID = trans->GetAccountID();
    int fromFundID = trans->GetFundID();
    int toAccountID = trans->GetToAccountID();
    int toFundID = trans->GetToFundID();
    int amount = trans->GetAmount();

    // Retrieve from account
    Account* fromAccount = nullptr;
    if (!accounts_.Retrieve(fromAccountID, fromAccount)) {
        std::cerr << "ERROR: Account " << fromAccountID << " not found. Transaction refused." << std::endl;
        trans->SetSuccess(false);
        delete trans;
        return;
    }

    // Retrieve to account
    Account* toAccount = nullptr;
    if (!accounts_.Retrieve(toAccountID, toAccount)) {
        std::cerr << "ERROR: Account " << toAccountID << " not found. Transaction refused." << std::endl;
        trans->SetSuccess(false);
        delete trans;
        return;
    }

    // Validate fund IDs
    if (fromFundID < 0 || fromFundID >= 10 || toFundID < 0 || toFundID >= 10) {
        std::cerr << "ERROR: Invalid fund ID. Transaction refused." << std::endl;
        trans->SetSuccess(false);
        delete trans;
        return;
    }

    // Execute transfer
    if (fromAccount->Transfer(fromFundID, toAccount, toFundID, amount)) {
        trans->SetSuccess(true);
        fromAccount->AddToHistory(trans);
        fromAccount->AddToFundHistory(fromFundID, trans);
        if (fromAccount != toAccount) {
            toAccount->AddToHistory(trans);
            toAccount->AddToFundHistory(toFundID, trans);
        } else {
            fromAccount->AddToFundHistory(toFundID, trans);
        }
    } else {
        std::cerr << "ERROR: Not enough funds to transfer " << amount
                  << " from " << fromAccount->GetName() << " (fund " << fromFundID
                  << ") to " << toAccount->GetName() << " (fund " << toFundID << ")" << std::endl;
        trans->SetSuccess(false);
        fromAccount->AddToHistory(trans);
        fromAccount->AddToFundHistory(fromFundID, trans);
    }
}

// Execute History transaction
void Bank::ExecuteHistory(Transaction* trans) {
    int accountID = trans->GetAccountID();

    // Retrieve account
    Account* account = nullptr;
    if (!accounts_.Retrieve(accountID, account)) {
        std::cerr << "ERROR: Account " << accountID << " not found." << std::endl;
        return;
    }

    account->DisplayHistory();
}

// Execute Fund History transaction
void Bank::ExecuteFundHistory(Transaction* trans) {
    int accountID = trans->GetAccountID();
    int fundID = trans->GetFundID();

    // Retrieve account
    Account* account = nullptr;
    if (!accounts_.Retrieve(accountID, account)) {
        std::cerr << "ERROR: Account " << accountID << " not found." << std::endl;
        return;
    }

    account->DisplayFundHistory(fundID);
}

// Phase 3: Display all accounts
void Bank::DisplayAllAccounts() const {
    std::cout << "\n\n";
    std::cout << "Account Balances:" << std::endl << std::endl;
    accounts_.Display();
}

// Helper to get linked fund ID
int Bank::GetLinkedFundID(int fundID) const {
    if (fundID == 0) return 1;
    if (fundID == 1) return 0;
    if (fundID == 2) return 3;
    if (fundID == 3) return 2;
    return -1;
}
