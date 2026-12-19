#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include "SolarRecord.h"

class SinglyLinkedList
{
private:

    struct Node
    {
        SolarRecord data;
        Node* next;

        Node(const SolarRecord& record)
        {
            data = record;
            next = nullptr;
        }
    };

    Node* head;
    Node* tail;

    int count;

public:

    // Constructor
    SinglyLinkedList()
    {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    // Prevent unsafe copying
    SinglyLinkedList(const SinglyLinkedList&) = delete;

    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    // Destructor
    ~SinglyLinkedList()
    {
        clear();
    }

    // Check whether list is empty
    bool isEmpty() const
    {
        return head == nullptr;
    }

    // Return total records
    int getSize() const
    {
        return count;
    }

    // Search record by ID
    SolarRecord* search(int recordID)
    {
        Node* current = head;

        while (current != nullptr)
        {
            if (current->data.recordID == recordID)
            {
                return &current->data;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Insert record at tail
    bool insert(SolarRecord record)
    {
        if (!isValidRecord(record))
            return false;

        if (search(record.recordID) != nullptr)
            return false;

        Node* newNode = new Node(record);

        if (head == nullptr)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }

        count++;

        return true;
    }

    // Update existing record
    bool update(int recordID, SolarRecord newValues)
    {
        SolarRecord* found = search(recordID);

        if (found == nullptr)
            return false;

        newValues.recordID = recordID;

        if (!isValidRecord(newValues))
            return false;

        *found = newValues;

        return true;
    }

    // Delete record
    bool remove(int recordID)
    {
        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr)
        {
            if (current->data.recordID == recordID)
            {
                if (previous == nullptr)
                {
                    head = current->next;
                }
                else
                {
                    previous->next = current->next;
                }

                if (current == tail)
                {
                    tail = previous;
                }

                delete current;

                count--;

                if (head == nullptr)
                {
                    tail = nullptr;
                }

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    // Display all records
    void displayAll() const
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty!" << endl;
            return;
        }

        Node* current = head;

        while (current != nullptr)
        {
            displayRecord(current->data);

            current = current->next;
        }

        cout << "Total Records: " << count << endl;
    }

    // Release all memory
    void clear()
    {
        Node* current = head;

        while (current != nullptr)
        {
            Node* temp = current;

            current = current->next;

            delete temp;
        }

        head = nullptr;
        tail = nullptr;
        count = 0;
    }
};

#endif