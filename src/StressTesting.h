
#ifndef STRESS_TESTING_H
#define STRESS_TESTING_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>

#include "SolarRecord.h"
#include "DynamicArray.h"
#include "SinglyLinkedList.h"
#include "BinarySearchTree.h"

using namespace std;

class StressTesting
{
private:

    static const int RECORD_COUNT = 100000;
    static const int EXTRA_OPERATIONS = 1000;

    // =====================================
    // CREATE VALID TEST RECORD
    // =====================================

    static SolarRecord createRecord(int id)
    {
        SolarRecord record;

        record.recordID = id;
        record.panelID = (id % 500) + 1;
        record.date = "2026-11-15";
        record.energyKWh = 4.5;
        record.voltage = 38.5;
        record.status = "Normal";

        return record;
    }

    // =====================================
    // TEST EMPTY STRUCTURE
    // =====================================

    template <typename Structure>
    static bool testEmptyStructure(Structure& ds)
    {
        bool passed = true;

        if (!ds.isEmpty())
            passed = false;

        if (ds.getSize() != 0)
            passed = false;

        if (ds.search(100001) != nullptr)
            passed = false;

        if (ds.remove(100001))
            passed = false;

        SolarRecord record = createRecord(100001);

        if (ds.update(100001, record))
            passed = false;

        return passed;
    }

    // =====================================
    // TEST INVALID RECORD
    // =====================================

    template <typename Structure>
    static bool testInvalidRecord(Structure& ds)
    {
        SolarRecord invalid = createRecord(-1);

        if (ds.insert(invalid))
            return false;

        if (ds.getSize() != 0)
            return false;

        return true;
    }

    // =====================================
    // TEST ONE DATA STRUCTURE
    // =====================================

    template <typename Structure>
    static bool testStructure(
        const string& name,
        int numberOfRecords)
    {
        Structure ds;

        int errors = 0;

        cout << "\n====================================\n";
        cout << "Testing: " << name << endl;
        cout << "====================================\n";

        // TEST 1: EMPTY STRUCTURE

        cout << "\n1. Empty Structure Test\n";

        if (!testEmptyStructure(ds))
        {
            cout << "FAILED\n";
            errors++;
        }
        else
        {
            cout << "PASSED\n";
        }

        // TEST 2: INVALID RECORD

        cout << "\n2. Invalid Record Test\n";

        if (!testInvalidRecord(ds))
        {
            cout << "FAILED\n";
            errors++;
        }
        else
        {
            cout << "PASSED\n";
        }

        // TEST 3: SHUFFLED INSERTION

        cout << "\n3. Insertion Test\n";

        vector<int> ids;

        for (int i = 0; i < numberOfRecords; i++)
        {
            ids.push_back(100001 + i);
        }

        mt19937 generator(12345);

        shuffle(
            ids.begin(),
            ids.end(),
            generator
        );

        int inserted = 0;

        for (int id : ids)
        {
            SolarRecord record = createRecord(id);

            if (ds.insert(record))
                inserted++;
            else
                errors++;
        }

        cout << "Inserted: " << inserted << endl;

        if (inserted != numberOfRecords)
        {
            cout << "Insertion count mismatch!\n";
            errors++;
        }

        if (ds.getSize() != numberOfRecords)
        {
            cout << "Incorrect structure size!\n";
            errors++;
        }

        // TEST 4: SEARCH ALL RECORDS

        cout << "\n4. Search Test\n";

        int successfulSearches = 0;

        for (int id : ids)
        {
            if (ds.search(id) != nullptr)
                successfulSearches++;
            else
                errors++;
        }

        cout << "Successful Searches: "
             << successfulSearches << endl;

        // TEST 5: SEARCH MISSING RECORDS

        cout << "\n5. Missing Record Search Test\n";

        int missingSearches = 0;

        for (int i = 0; i < EXTRA_OPERATIONS; i++)
        {
            if (ds.search(2000000000 + i) == nullptr)
                missingSearches++;
            else
                errors++;
        }

        cout << "Correct Missing Searches: "
             << missingSearches << endl;

        // TEST 6: DUPLICATE INSERTION

        cout << "\n6. Duplicate Insertion Test\n";

        SolarRecord duplicate = createRecord(ids[0]);

        if (ds.insert(duplicate))
        {
            cout << "Duplicate was incorrectly accepted!\n";
            errors++;
        }
        else
        {
            cout << "Duplicate correctly rejected.\n";
        }

        if (ds.getSize() != numberOfRecords)
            errors++;

        // TEST 7: UPDATE RECORDS

        cout << "\n7. Update Test\n";

        int successfulUpdates = 0;

        for (int i = 0; i < EXTRA_OPERATIONS; i++)
        {
            int id = ids[i];

            SolarRecord updated = createRecord(id);

            updated.energyKWh = 6.75;
            updated.voltage = 40.5;
            updated.status = "Warning";

            if (ds.update(id, updated))
            {
                successfulUpdates++;

                SolarRecord* found = ds.search(id);

                if (found == nullptr ||
                    found->energyKWh != 6.75 ||
                    found->voltage != 40.5 ||
                    found->status != "Warning" ||
                    found->recordID != id)
                {
                    errors++;
                }
            }
            else
            {
                errors++;
            }
        }

        cout << "Successful Updates: "
             << successfulUpdates << endl;

        // TEST 8: UPDATE MISSING RECORD

        cout << "\n8. Missing Record Update Test\n";

        SolarRecord missing = createRecord(2000000000);

        if (ds.update(2000000000, missing))
            errors++;
        else
            cout << "Missing update correctly rejected.\n";

        // TEST 9: DELETE RECORDS

        cout << "\n9. Deletion Test\n";

        int successfulDeletes = 0;

        for (int i = 0; i < EXTRA_OPERATIONS; i++)
        {
            int id = ids[i];

            if (ds.remove(id))
                successfulDeletes++;
            else
                errors++;
        }

        cout << "Successful Deletions: "
             << successfulDeletes << endl;

        // TEST 10: DELETE MISSING RECORD

        cout << "\n10. Missing Record Deletion Test\n";

        if (ds.remove(2000000000))
            errors++;
        else
            cout << "Missing deletion correctly rejected.\n";

        // TEST 11: VERIFY REMAINING RECORDS

        cout << "\n11. Remaining Record Verification\n";

        int expectedSize =
            numberOfRecords - EXTRA_OPERATIONS;

        if (ds.getSize() != expectedSize)
        {
            cout << "Incorrect final size!\n";
            errors++;
        }
        else
        {
            cout << "Correct remaining size: "
                 << ds.getSize() << endl;
        }

        // Check deleted records are absent

        for (int i = 0; i < EXTRA_OPERATIONS; i++)
        {
            if (ds.search(ids[i]) != nullptr)
                errors++;
        }

        // Check remaining records still exist

        for (int i = EXTRA_OPERATIONS;
             i < numberOfRecords;
             i++)
        {
            if (ds.search(ids[i]) == nullptr)
                errors++;
        }

        // TEST 12: CLEAR STRUCTURE

        cout << "\n12. Memory Cleanup Test\n";

        ds.clear();

        if (!ds.isEmpty())
        {
            cout << "Structure is not empty after clear!\n";
            errors++;
        }

        if (ds.getSize() != 0)
        {
            cout << "Size is not zero after clear!\n";
            errors++;
        }

        // TEST 13: REUSE AFTER CLEAR

        cout << "\n13. Reuse After Clear Test\n";

        SolarRecord reuse = createRecord(900001);

        if (!ds.insert(reuse))
        {
            cout << "Reinsertion failed!\n";
            errors++;
        }

        if (ds.search(900001) == nullptr)
            errors++;

        ds.clear();

        // FINAL RESULT

        cout << "\n====================================\n";
        cout << "RESULT: " << name << endl;
        cout << "Total Errors: " << errors << endl;

        if (errors == 0)
        {
            cout << "STATUS: PASS\n";
        }
        else
        {
            cout << "STATUS: FAIL\n";
        }

        cout << "====================================\n";

        return errors == 0;
    }

public:

    // =====================================
    // RUN ALL STRESS TESTS
    // =====================================

    static void runAll()
    {
        int passed = 0;

        const int total = 3;

        cout << "\n\n";
        cout << "========================================\n";
        cout << "       SOLARLOG STRESS TESTING\n";
        cout << "========================================\n";

        cout << "Records per structure: "
             << RECORD_COUNT << endl;

        cout << "Extra update/delete operations: "
             << EXTRA_OPERATIONS << endl;

        // DYNAMIC ARRAY

        if (testStructure<DynamicArray>(
            "Dynamic Array",
            RECORD_COUNT))
        {
            passed++;
        }

        // SINGLY LINKED LIST

        if (testStructure<SinglyLinkedList>(
            "Singly Linked List",
            RECORD_COUNT))
        {
            passed++;
        }

        // BINARY SEARCH TREE

        if (testStructure<BinarySearchTree>(
            "Binary Search Tree",
            RECORD_COUNT))
        {
            passed++;
        }

        // FINAL SUMMARY

        cout << "\n\n";
        cout << "========================================\n";
        cout << "       FINAL STRESS TEST SUMMARY\n";
        cout << "========================================\n";

        cout << "Total Structures: " << total << endl;
        cout << "Passed: " << passed << endl;
        cout << "Failed: " << total - passed << endl;

        if (passed == total)
        {
            cout << "\nALL STRESS TESTS PASSED!\n";
        }
        else
        {
            cout << "\nSOME STRESS TESTS FAILED!\n";
        }

        cout << "========================================\n";
    }
};

#endif
