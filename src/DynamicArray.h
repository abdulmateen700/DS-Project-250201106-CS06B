
#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "SolarRecord.h"

class DynamicArray
{
private:
    SolarRecord* records;
    int size;
    int capacity;

    // Increase array capacity when it becomes full
    void resize()
    {
        int newCapacity = capacity * 2;

        SolarRecord* newRecords = new SolarRecord[newCapacity];

        for (int i = 0; i < size; i++)
        {
            newRecords[i] = records[i];
        }

        delete[] records;

        records = newRecords;
        capacity = newCapacity;
    }

public:
    // Constructor
    DynamicArray()
    {
        capacity = 2;
        size = 0;
        records = new SolarRecord[capacity];
    }

    // Prevent unsafe copying of dynamic memory
    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    // Destructor
    ~DynamicArray()
    {
        delete[] records;
    }

    // Insert a new record
    bool insert(SolarRecord record)
    {
        if (!isValidRecord(record))
            return false;

        if (search(record.recordID) != nullptr)
            return false;

        if (size == capacity)
            resize();

        records[size] = record;
        size++;

        return true;
    }

    // Search record by ID
    SolarRecord* search(int recordID)
    {
        for (int i = 0; i < size; i++)
        {
            if (records[i].recordID == recordID)
                return &records[i];
        }

        return nullptr;
    }

    // Update record without changing its ID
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

    // Delete record by ID
    bool remove(int recordID)
    {
        int index = -1;

        for (int i = 0; i < size; i++)
        {
            if (records[i].recordID == recordID)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
            return false;

        for (int i = index; i < size - 1; i++)
        {
            records[i] = records[i + 1];
        }

        size--;

        return true;
    }

    // Display all records
    void displayAll()
    {
        if (size == 0)
        {
            cout << "Array is empty!" << endl;
            return;
        }

        for (int i = 0; i < size; i++)
        {
            displayRecord(records[i]);
        }
    }

    int getSize()
    {
        return size;
    }

    int getCapacity()
    {
        return capacity;
    }
};

#endif
