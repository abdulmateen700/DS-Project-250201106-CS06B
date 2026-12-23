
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

    static const int RECORD_COUNT = 10000;
    static const int EXTRA_OPERATIONS = 1000;

    // Create valid test record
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

    // Test empty structure
    template <typename Structure>
    static bool testEmptyStructure(Structure& ds)
    {
        return ds.isEmpty() &&
               ds.getSize() == 0 &&
               ds.search(100001) == nullptr &&
               !ds.remove(100001);
    }

    // Test invalid record
    template <typename Structure>
    static bool testInvalidRecord(Structure& ds)
    {
        SolarRecord invalid = createRecord(-1);

        return !ds.insert(invalid) &&
               ds.getSize() == 0;
    }

    // Test complete structure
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

        if (testEmptyStructure(ds))
            cout << "[PASS] Empty structure\n";
        else
        {
            cout << "[FAIL] Empty structure\n";
            errors++;
        }

        // TEST 2: INVALID RECORD

        cout << "\n2. Invalid Record Test\n";

        if (testInvalidRecord(ds))
            cout << "[PASS] Invalid record rejected\n";
        else
        {
            cout << "[FAIL] Invalid record test\n";
            errors++;
        }

        // TEST 3: SHUFFLED INSERTION

        cout << "\n3. Insertion Test\n";

        vector<int> ids;

        for (int i = 0; i < numberOfRecords; i++)
        {
            ids.push_back(100001 + i);
        }

        mt19937 generator(12345);

        shuffle(ids.begin(), ids.end(), generator);

        int inserted = 0;

        for (int id : ids)
        {
            SolarRecord record = createRecord(id);

            if (ds.insert(record))
                inserted++;
            else
                errors++;
        }

        cout << "Expected Insertions: "
             << numberOfRecords << endl;

        cout << "Successful Insertions: "
             << inserted << endl;

        if (inserted != numberOfRecords ||
            ds.getSize() != numberOfRecords)
        {
            cout << "[FAIL] Insertion verification\n";
            errors++;
        }
        else
        {
            cout << "[PASS] Insertion verification\n";
        }

        // TEST 4: SEARCH EXISTING RECORDS

        cout << "\n4. Existing Search Test\n";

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

        if (successfulSearches == numberOfRecords)
            cout << "[PASS] All records found\n";
        else
            cout << "[FAIL] Search verification\n";

        // TEST 5: MISSING RECORD SEARCH

        cout << "\n5. Missing Search Test\n";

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

        if (missingSearches == EXTRA_OPERATIONS)
            cout << "[PASS] Missing records handled\n";
        else
        {
            cout << "[FAIL] Missing search test\n";
            errors++;
        }

        // TEST 6: DUPLICATE INSERTION

        cout << "\n6. Duplicate Insertion Test\n";

        SolarRecord duplicate = createRecord(ids[0]);

        if (!ds.insert(duplicate) &&
            ds.getSize() == numberOfRecords)
        {
            cout << "[PASS] Duplicate rejected\n";
        }
        else
        {
            cout << "[FAIL] Duplicate insertion\n";
            errors++;
        }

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
                SolarRecord* found = ds.search(id);

                if (found != nullptr &&
                    found->recordID == id &&
                    found->energyKWh == 6.75 &&
                    found->voltage == 40.5 &&
                    found->status == "Warning")
                {
                    successfulUpdates++;
                }
                else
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

        if (successfulUpdates == EXTRA_OPERATIONS)
            cout << "[PASS] Update verification\n";
        else
        {
            cout << "[FAIL] Update verification\n";
            errors++;
        }

        // TEST 8: MISSING UPDATE

        cout << "\n8. Missing Update Test\n";

        SolarRecord missing = createRecord(2000000000);

        if (!ds.update(2000000000, missing))
            cout << "[PASS] Missing update rejected\n";
        else
        {
            cout << "[FAIL] Missing update accepted\n";
            errors++;
        }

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

        if (successfulDeletes == EXTRA_OPERATIONS)
            cout << "[PASS] Deletion verification\n";
        else
        {
            cout << "[FAIL] Deletion verification\n";
            errors++;
        }

        // TEST 10: MISSING DELETION

        cout << "\n10. Missing Deletion Test\n";

        if (!ds.remove(2000000000))
            cout << "[PASS] Missing deletion rejected\n";
        else
        {
            cout << "[FAIL] Missing deletion accepted\n";
            errors++;
        }

        // TEST 11: VERIFY REMAINING RECORDS

        cout << "\n11. Remaining Record Verification\n";

        int expectedSize =
            numberOfRecords - EXTRA_OPERATIONS;

        if (ds.getSize() == expectedSize)
        {
            cout << "[PASS] Correct remaining size: "
                 << ds.getSize() << endl;
        }
        else
        {
            cout << "[FAIL] Incorrect remaining size\n";
            errors++;
        }

        // Verify deleted records are absent

        int deletedRecordsFound = 0;

        for (int i = 0; i < EXTRA_OPERATIONS; i++)
        {
            if (ds.search(ids[i]) != nullptr)
                deletedRecordsFound++;
        }

        if (deletedRecordsFound == 0)
            cout << "[PASS] Deleted records absent\n";
        else
        {
            cout << "[FAIL] Deleted records still exist\n";
            errors++;
        }

        // Verify remaining records exist

        int remainingRecordsFound = 0;

        for (int i = EXTRA_OPERATIONS;
             i < numberOfRecords; i++)
        {
            if (ds.search(ids[i]) != nullptr)
                remainingRecordsFound++;
        }

        cout << "Remaining Records Found: "
             << remainingRecordsFound << endl;

        if (remainingRecordsFound ==
            expectedSize)
        {
            cout << "[PASS] Remaining records verified\n";
        }
        else
        {
            cout << "[FAIL] Remaining record verification\n";
            errors++;
        }

        // TEST 12: CLEAR STRUCTURE

        cout << "\n12. Memory Cleanup Test\n";

        ds.clear();

        if (ds.isEmpty() && ds.getSize() == 0)
            cout << "[PASS] Structure cleared\n";
        else
        {
            cout << "[FAIL] Structure clearing\n";
            errors++;
        }

        // TEST 13: REUSE STRUCTURE

        cout << "\n13. Reuse After Clear Test\n";

        SolarRecord reuse = createRecord(900001);

        if (ds.insert(reuse) &&
            ds.search(900001) != nullptr &&
            ds.getSize() == 1)
        {
            cout << "[PASS] Structure reused successfully\n";
        }
        else
        {
            cout << "[FAIL] Structure reuse\n";
            errors++;
        }

        ds.clear();

        // FINAL RESULT

        cout << "\n====================================\n";
        cout << "RESULT: " << name << endl;
        cout << "Total Errors: " << errors << endl;

        if (errors == 0)
            cout << "STATUS: PASS\n";
        else
            cout << "STATUS: FAIL\n";

        cout << "====================================\n";

        return errors == 0;
    }

public:

    // Run all stress tests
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
            cout << "\nALL STRESS TESTS PASSED!\n";
        else
            cout << "\nSOME STRESS TESTS FAILED!\n";

        cout << "========================================\n";
    }
};

#endif
