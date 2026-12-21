
#ifndef TESTING_H
#define TESTING_H

#include <iostream>
#include <string>

#include "SolarRecord.h"
#include "DynamicArray.h"
#include "SinglyLinkedList.h"
#include "BinarySearchTree.h"

using namespace std;

// Create a valid test record
inline SolarRecord createTestRecord(
    int id,
    int panel,
    double energy)
{
    SolarRecord record;

    record.recordID = id;
    record.panelID = panel;
    record.date = "2026-11-03";
    record.energyKWh = energy;
    record.voltage = 38.5;
    record.status = "Normal";

    return record;
}

// Print test result
inline void showTestResult(
    const string& testName,
    bool passed,
    int& total,
    int& successful)
{
    total++;

    if (passed)
    {
        successful++;
        cout << "[PASS] " << testName << endl;
    }
    else
    {
        cout << "[FAIL] " << testName << endl;
    }
}

// Run the same tests on any data structure
template <typename Structure>
void testStructure(
    Structure& ds,
    const string& structureName,
    int& total,
    int& successful)
{
    cout << "\n====================================\n";
    cout << "Testing: " << structureName << endl;
    cout << "====================================\n";

    SolarRecord r1 = createTestRecord(900001, 101, 4.5);
    SolarRecord r2 = createTestRecord(900002, 102, 5.2);
    SolarRecord r3 = createTestRecord(900003, 103, 6.1);

    // TEST 1: Empty structure
    showTestResult(
        "Structure initially empty",
        ds.getSize() == 0 &&
        ds.search(900001) == nullptr,
        total, successful
    );

    // TEST 2: Insert first record
    showTestResult(
        "Insert first valid record",
        ds.insert(r1),
        total, successful
    );

    // TEST 3: Insert second record
    showTestResult(
        "Insert second valid record",
        ds.insert(r2),
        total, successful
    );

    // TEST 4: Insert third record
    showTestResult(
        "Insert third valid record",
        ds.insert(r3),
        total, successful
    );

    // TEST 5: Check size
    showTestResult(
        "Record count is three",
        ds.getSize() == 3,
        total, successful
    );

    // TEST 6: Duplicate ID
    showTestResult(
        "Reject duplicate record ID",
        !ds.insert(r1),
        total, successful
    );

    // TEST 7: Invalid record
    SolarRecord invalid = createTestRecord(
        900004, 104, -5.0
    );

    showTestResult(
        "Reject invalid energy value",
        !ds.insert(invalid),
        total, successful
    );

    // TEST 8: Search existing record
    SolarRecord* found = ds.search(900002);

    showTestResult(
        "Find existing record",
        found != nullptr &&
        found->recordID == 900002,
        total, successful
    );

    // TEST 9: Search missing record
    showTestResult(
        "Handle nonexistent record search",
        ds.search(999999) == nullptr,
        total, successful
    );

    // TEST 10: Update existing record
    SolarRecord updated = createTestRecord(
        900002, 202, 7.5
    );

    bool updateResult = ds.update(900002, updated);

    SolarRecord* updatedRecord = ds.search(900002);

    showTestResult(
        "Update existing record",
        updateResult &&
        updatedRecord != nullptr &&
        updatedRecord->panelID == 202 &&
        updatedRecord->energyKWh == 7.5,
        total, successful
    );

    // TEST 11: Update nonexistent record
    showTestResult(
        "Reject update of missing record",
        !ds.update(999999, updated),
        total, successful
    );

    // TEST 12: Delete first record
    showTestResult(
        "Delete existing record",
        ds.remove(900001) &&
        ds.search(900001) == nullptr,
        total, successful
    );

    // TEST 13: Delete nonexistent record
    showTestResult(
        "Handle deletion of missing record",
        !ds.remove(999999),
        total, successful
    );

    // TEST 14: Check size after deletion
    showTestResult(
        "Record count is two after deletion",
        ds.getSize() == 2,
        total, successful
    );

    // TEST 15: Delete remaining records
    bool deletedSecond = ds.remove(900002);
    bool deletedThird = ds.remove(900003);

    showTestResult(
        "Delete remaining records",
        deletedSecond && deletedThird,
        total, successful
    );

    // TEST 16: Check empty structure
    showTestResult(
        "Structure is empty after deletion",
        ds.getSize() == 0 &&
        ds.search(900001) == nullptr,
        total, successful
    );
}

// Run tests for all three structures
inline void runAllTests()
{
    int total = 0;
    int successful = 0;

    cout << "\n";
    cout << "========================================\n";
    cout << "       SOLARLOG CORRECTNESS TESTING\n";
    cout << "========================================\n";

    DynamicArray array;

    testStructure(
        array,
        "DYNAMIC ARRAY",
        total,
        successful
    );

    SinglyLinkedList list;

    testStructure(
        list,
        "SINGLY LINKED LIST",
        total,
        successful
    );

    BinarySearchTree tree;

    testStructure(
        tree,
        "BINARY SEARCH TREE",
        total,
        successful
    );

    cout << "\n========================================\n";
    cout << "           FINAL TEST SUMMARY\n";
    cout << "========================================\n";

    cout << "Total Tests: " << total << endl;
    cout << "Passed Tests: " << successful << endl;
    cout << "Failed Tests: " << total - successful << endl;

    if (successful == total)
    {
        cout << "\nALL TESTS PASSED SUCCESSFULLY!\n";
    }
    else
    {
        cout << "\nSOME TESTS FAILED. CHECK THE CODE.\n";
    }

    cout << "========================================\n";
}

#endif
