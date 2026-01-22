#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <iostream>

class Transaction {
public:
    // Constructors for different transaction types

    // For Open (O)
    Transaction(char type, int accountID, int fundID,
                const std::string& firstName, const std::string& lastName);

    // For Deposit (D) and Withdraw (W)
    Transaction(char type, int accountID, int fundID, int amount);

    // For Transfer (T)
    Transaction(char type, int fromAccountID, int fromFundID,
                int toAccountID, int toFundID, int amount);

    // For History (H) - single parameter
    Transaction(char type, int accountID);

    // For Fund History (F) - two parameters
    Transaction(char type, int accountID, int fundID);

    // Getters
    char GetType() const;
    int GetAccountID() const;
    int GetFundID() const;
    int GetAmount() const;
    int GetToAccountID() const;
    int GetToFundID() const;
    std::string GetFirstName() const;
    std::string GetLastName() const;
    bool IsSuccess() const;

    // Setters
    void SetSuccess(bool success);

    // Display
    void Display() const;
    friend std::ostream& operator<<(std::ostream& os, const Transaction& trans);

private:
    char type_;                // O, D, W, T, H, F
    int accountID_;
    int fundID_;
    int amount_;
    int toAccountID_;          // For transfers
    int toFundID_;             // For transfers
    std::string firstName_;    // For open
    std::string lastName_;     // For open
    bool success_;             // Whether transaction succeeded
};

#endif
