#ifndef BSTREE_H
#define BSTREE_H

class Account;  // Forward declaration

class BSTree {
public:
    BSTree();
    BSTree(const BSTree& tree);
    ~BSTree();
    bool Insert(Account *account);
    // retrieve object, first parameter is the ID of the account
    // second parameter holds pointer to found object, NULL if not found
    bool Retrieve(const int& account_id, Account*& account) const;
    // Delete object, first parameter is the ID of the account
    // second parameter holds pointer to found object, NULL if not found
    bool Delete(const int& account_id, Account*& account);
    BSTree& operator=(const BSTree& tree);
    // displays the contents of a tree to cout; you could also overload operator<<
    void Display() const;
    int Size() const;
    bool Empty() const;

private:
    struct Node {
        Account* p_acct;
        Node* right;
        Node* left;
    };

    Node* root_;

    // Helper functions
    Node* InsertHelper(Node* node, Account* account);
    bool RetrieveHelper(Node* node, const int& account_id, Account*& account) const;
    Node* DeleteHelper(Node* node, const int& account_id, Account*& account);
    Node* FindMin(Node* node) const;
    void DisplayHelper(Node* node) const;
    int SizeHelper(Node* node) const;
    void CopyHelper(Node*& thisNode, Node* otherNode);
    void ClearHelper(Node* node);
};

#endif //BSTREE_H
