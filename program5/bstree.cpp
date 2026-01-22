#include "bstree.h"
#include "account.h"
#include <iostream>

// Constructor
BSTree::BSTree() : root_(nullptr) {}

// Copy constructor
BSTree::BSTree(const BSTree& tree) : root_(nullptr) {
    CopyHelper(root_, tree.root_);
}

// Destructor
BSTree::~BSTree() {
    ClearHelper(root_);
}

// Insert account into tree
bool BSTree::Insert(Account* account) {
    if (account == nullptr) {
        return false;
    }
    root_ = InsertHelper(root_, account);
    return true;
}

// Helper function for Insert
BSTree::Node* BSTree::InsertHelper(Node* node, Account* account) {
    if (node == nullptr) {
        Node* newNode = new Node;
        newNode->p_acct = account;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }

    if (account->GetID() < node->p_acct->GetID()) {
        node->left = InsertHelper(node->left, account);
    } else if (account->GetID() > node->p_acct->GetID()) {
        node->right = InsertHelper(node->right, account);
    }
    // If equal, don't insert (duplicate)

    return node;
}

// Retrieve account from tree
bool BSTree::Retrieve(const int& account_id, Account*& account) const {
    return RetrieveHelper(root_, account_id, account);
}

// Helper function for Retrieve
bool BSTree::RetrieveHelper(Node* node, const int& account_id, Account*& account) const {
    if (node == nullptr) {
        account = nullptr;
        return false;
    }

    if (account_id == node->p_acct->GetID()) {
        account = node->p_acct;
        return true;
    } else if (account_id < node->p_acct->GetID()) {
        return RetrieveHelper(node->left, account_id, account);
    } else {
        return RetrieveHelper(node->right, account_id, account);
    }
}

// Delete account from tree
bool BSTree::Delete(const int& account_id, Account*& account) {
    root_ = DeleteHelper(root_, account_id, account);
    return account != nullptr;
}

// Helper function for Delete
BSTree::Node* BSTree::DeleteHelper(Node* node, const int& account_id, Account*& account) {
    if (node == nullptr) {
        account = nullptr;
        return nullptr;
    }

    if (account_id < node->p_acct->GetID()) {
        node->left = DeleteHelper(node->left, account_id, account);
    } else if (account_id > node->p_acct->GetID()) {
        node->right = DeleteHelper(node->right, account_id, account);
    } else {
        // Found the node to delete
        account = node->p_acct;

        // Case 1: No children
        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            return nullptr;
        }
        // Case 2: One child
        else if (node->left == nullptr) {
            Node* temp = node->right;
            delete node;
            return temp;
        } else if (node->right == nullptr) {
            Node* temp = node->left;
            delete node;
            return temp;
        }
        // Case 3: Two children
        else {
            Node* minNode = FindMin(node->right);
            node->p_acct = minNode->p_acct;
            Account* tempAccount;
            node->right = DeleteHelper(node->right, minNode->p_acct->GetID(), tempAccount);
        }
    }

    return node;
}

// Find minimum node in subtree
BSTree::Node* BSTree::FindMin(Node* node) const {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// Assignment operator
BSTree& BSTree::operator=(const BSTree& tree) {
    if (this != &tree) {
        ClearHelper(root_);
        root_ = nullptr;
        CopyHelper(root_, tree.root_);
    }
    return *this;
}

// Display tree in order
void BSTree::Display() const {
    DisplayHelper(root_);
    std::cout << std::endl;
}

// Helper function for Display
void BSTree::DisplayHelper(Node* node) const {
    if (node != nullptr) {
        DisplayHelper(node->left);
        node->p_acct->Display();
        std::cout << std::endl;
        DisplayHelper(node->right);
    }
}

// Get size of tree
int BSTree::Size() const {
    return SizeHelper(root_);
}

// Helper function for Size
int BSTree::SizeHelper(Node* node) const {
    if (node == nullptr) {
        return 0;
    }
    return 1 + SizeHelper(node->left) + SizeHelper(node->right);
}

// Check if tree is empty
bool BSTree::Empty() const {
    return root_ == nullptr;
}

// Helper function to copy tree
void BSTree::CopyHelper(Node*& thisNode, Node* otherNode) {
    if (otherNode == nullptr) {
        thisNode = nullptr;
        return;
    }

    thisNode = new Node;
    thisNode->p_acct = otherNode->p_acct;
    thisNode->left = nullptr;
    thisNode->right = nullptr;

    CopyHelper(thisNode->left, otherNode->left);
    CopyHelper(thisNode->right, otherNode->right);
}

// Helper function to clear tree
void BSTree::ClearHelper(Node* node) {
    if (node != nullptr) {
        ClearHelper(node->left);
        ClearHelper(node->right);
        delete node->p_acct;  // Delete the account
        delete node;          // Delete the node
    }
}
