#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

#include "SolarRecord.h"

class BinarySearchTree
{
private:

    struct Node
    {
        SolarRecord data;

        Node* left;
        Node* right;

        Node(const SolarRecord& record)
        {
            data = record;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;
    int count;


    // Insert helper
    Node* insertNode(Node* node, SolarRecord record, bool& inserted)
    {
        if (node == nullptr)
        {
            inserted = true;
            return new Node(record);
        }

        if (record.recordID < node->data.recordID)
        {
            node->left = insertNode(
                node->left, record, inserted
            );
        }
        else if (record.recordID > node->data.recordID)
        {
            node->right = insertNode(
                node->right, record, inserted
            );
        }

        return node;
    }


    // Search helper
    Node* searchNode(Node* node, int recordID) const
    {
        if (node == nullptr)
            return nullptr;

        if (recordID == node->data.recordID)
            return node;

        if (recordID < node->data.recordID)
            return searchNode(node->left, recordID);

        return searchNode(node->right, recordID);
    }


    // Find minimum node
    Node* findMinimum(Node* node) const
    {
        while (node != nullptr && node->left != nullptr)
        {
            node = node->left;
        }

        return node;
    }


    // Delete helper
    Node* deleteNode(Node* node, int recordID, bool& deleted)
    {
        if (node == nullptr)
            return nullptr;

        if (recordID < node->data.recordID)
        {
            node->left = deleteNode(
                node->left, recordID, deleted
            );
        }
        else if (recordID > node->data.recordID)
        {
            node->right = deleteNode(
                node->right, recordID, deleted
            );
        }
        else
        {
            deleted = true;

            // Case 1: No child
            if (node->left == nullptr &&
                node->right == nullptr)
            {
                delete node;
                return nullptr;
            }

            // Case 2: One child
            if (node->left == nullptr)
            {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == nullptr)
            {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Case 3: Two children
            Node* successor = findMinimum(node->right);

            node->data = successor->data;

            bool successorDeleted = false;

            node->right = deleteNode(
                node->right,
                successor->data.recordID,
                successorDeleted
            );
        }

        return node;
    }


    // Inorder traversal
    void inorder(Node* node) const
    {
        if (node == nullptr)
            return;

        inorder(node->left);

        displayRecord(node->data);

        inorder(node->right);
    }


    // Clear tree
    void clearTree(Node* node)
    {
        if (node == nullptr)
            return;

        clearTree(node->left);
        clearTree(node->right);

        delete node;
    }


public:

    // Constructor
    BinarySearchTree()
    {
        root = nullptr;
        count = 0;
    }


    // Prevent unsafe copying
    BinarySearchTree(const BinarySearchTree&) = delete;

    BinarySearchTree& operator=(const BinarySearchTree&) = delete;


    // Destructor
    ~BinarySearchTree()
    {
        clear();
    }


    // Check empty
    bool isEmpty() const
    {
        return root == nullptr;
    }


    // Get size
    int getSize() const
    {
        return count;
    }


    // Insert record
    bool insert(SolarRecord record)
    {
        if (!isValidRecord(record))
            return false;

        bool inserted = false;

        root = insertNode(root, record, inserted);

        if (inserted)
            count++;

        return inserted;
    }


    // Search record
    SolarRecord* search(int recordID)
    {
        Node* result = searchNode(root, recordID);

        if (result == nullptr)
            return nullptr;

        return &result->data;
    }


    // Update record
    bool update(int recordID, SolarRecord newValues)
    {
        Node* found = searchNode(root, recordID);

        if (found == nullptr)
            return false;

        newValues.recordID = recordID;

        if (!isValidRecord(newValues))
            return false;

        found->data = newValues;

        return true;
    }


    // Delete record
    bool remove(int recordID)
    {
        bool deleted = false;

        root = deleteNode(root, recordID, deleted);

        if (deleted)
            count--;

        return deleted;
    }


    // Display records in sorted order
    void displayAll() const
    {
        if (root == nullptr)
        {
            cout << "Binary Search Tree is empty!" << endl;
            return;
        }

        cout << "\n========== BINARY SEARCH TREE ==========\n";

        inorder(root);

        cout << "Total Records: " << count << endl;
    }


    // Clear tree
    void clear()
    {
        clearTree(root);

        root = nullptr;
        count = 0;
    }

};

#endif
