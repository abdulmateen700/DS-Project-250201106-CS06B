#include <iostream>

#include "DynamicArray.h"
#include "SinglyLinkedList.h"
#include "BinarySearchTree.h"

using namespace std;

int main()
{
    // =========================================
    // CREATE THREE DATA STRUCTURES
    // =========================================

    DynamicArray array;
    SinglyLinkedList list;
    BinarySearchTree bst;


    // =========================================
    // CREATE SAMPLE SOLAR RECORDS
    // =========================================

    SolarRecord r1 = {
        100001, 24, "2026-11-03", 4.75, 38.2, "Normal"
    };

    SolarRecord r2 = {
        100002, 18, "2026-11-04", 3.90, 37.6, "Normal"
    };

    SolarRecord r3 = {
        100003, 15, "2026-11-05", 5.20, 39.1, "Warning"
    };


    // =========================================
    // INSERTION
    // =========================================

    cout << "\n========== INSERTION ==========\n";

    cout << "\nDynamic Array:\n";

    cout << array.insert(r2) << endl;
    cout << array.insert(r1) << endl;
    cout << array.insert(r3) << endl;


    cout << "\nSingly Linked List:\n";

    cout << list.insert(r2) << endl;
    cout << list.insert(r1) << endl;
    cout << list.insert(r3) << endl;


    cout << "\nBinary Search Tree:\n";

    cout << bst.insert(r2) << endl;
    cout << bst.insert(r1) << endl;
    cout << bst.insert(r3) << endl;


    // =========================================
    // DUPLICATE INSERTION TEST
    // =========================================

    cout << "\n========== DUPLICATE INSERTION TEST ==========\n";

    cout << "Dynamic Array: "
         << array.insert(r1) << endl;

    cout << "Singly Linked List: "
         << list.insert(r1) << endl;

    cout << "Binary Search Tree: "
         << bst.insert(r1) << endl;


    // =========================================
    // CHECK RECORD COUNTS
    // =========================================

    cout << "\n========== RECORD COUNTS ==========\n";

    cout << "Dynamic Array: "
         << array.getSize() << endl;

    cout << "Singly Linked List: "
         << list.getSize() << endl;

    cout << "Binary Search Tree: "
         << bst.getSize() << endl;


    // =========================================
    // SEARCHING
    // =========================================

    cout << "\n========== SEARCHING ==========\n";

    cout << "\nSearching Record ID: 100002\n";


    SolarRecord* foundArray = array.search(100002);

    if (foundArray != nullptr)
    {
        cout << "\nDynamic Array: Record Found!\n";
        displayRecord(*foundArray);
    }
    else
    {
        cout << "Dynamic Array: Record Not Found!\n";
    }


    SolarRecord* foundList = list.search(100002);

    if (foundList != nullptr)
    {
        cout << "\nSingly Linked List: Record Found!\n";
        displayRecord(*foundList);
    }
    else
    {
        cout << "Singly Linked List: Record Not Found!\n";
    }


    SolarRecord* foundBST = bst.search(100002);

    if (foundBST != nullptr)
    {
        cout << "\nBinary Search Tree: Record Found!\n";
        displayRecord(*foundBST);
    }
    else
    {
        cout << "Binary Search Tree: Record Not Found!\n";
    }


    // =========================================
    // SEARCH NON-EXISTING RECORD
    // =========================================

    cout << "\n========== SEARCH MISSING RECORD ==========\n";

    cout << "Searching Record ID: 999999\n";

    cout << "Dynamic Array: "
         << (array.search(999999) == nullptr ? "Not Found" : "Found")
         << endl;

    cout << "Singly Linked List: "
         << (list.search(999999) == nullptr ? "Not Found" : "Found")
         << endl;

    cout << "Binary Search Tree: "
         << (bst.search(999999) == nullptr ? "Not Found" : "Found")
         << endl;


    // =========================================
    // UPDATE RECORD
    // =========================================

    cout << "\n========== UPDATING ==========\n";

    SolarRecord updatedRecord = {
        100002, 30, "2026-11-06", 5.50, 39.5, "Normal"
    };


    cout << "Dynamic Array Update: ";

    if (array.update(100002, updatedRecord))
        cout << "Successful!\n";
    else
        cout << "Failed!\n";


    cout << "Singly Linked List Update: ";

    if (list.update(100002, updatedRecord))
        cout << "Successful!\n";
    else
        cout << "Failed!\n";


    cout << "Binary Search Tree Update: ";

    if (bst.update(100002, updatedRecord))
        cout << "Successful!\n";
    else
        cout << "Failed!\n";


    // =========================================
    // VERIFY UPDATED RECORD
    // =========================================

    cout << "\n========== VERIFY UPDATED RECORD ==========\n";

    SolarRecord* updatedArray = array.search(100002);
    SolarRecord* updatedList = list.search(100002);
    SolarRecord* updatedBST = bst.search(100002);

    if (updatedArray != nullptr)
        displayRecord(*updatedArray);

    if (updatedList != nullptr)
        displayRecord(*updatedList);

    if (updatedBST != nullptr)
        displayRecord(*updatedBST);


    // =========================================
    // DELETION
    // =========================================

    cout << "\n========== DELETION ==========\n";

    cout << "Deleting Record ID: 100002\n";


    cout << "\nDynamic Array: ";

    if (array.remove(100002))
        cout << "Deleted Successfully!\n";
    else
        cout << "Record Not Found!\n";


    cout << "Singly Linked List: ";

    if (list.remove(100002))
        cout << "Deleted Successfully!\n";
    else
        cout << "Record Not Found!\n";


    cout << "Binary Search Tree: ";

    if (bst.remove(100002))
        cout << "Deleted Successfully!\n";
    else
        cout << "Record Not Found!\n";


    // =========================================
    // VERIFY DELETION
    // =========================================

    cout << "\n========== VERIFY DELETION ==========\n";

    cout << "Dynamic Array: "
         << (array.search(100002) == nullptr ? "Record Deleted" : "Record Exists")
         << endl;

    cout << "Singly Linked List: "
         << (list.search(100002) == nullptr ? "Record Deleted" : "Record Exists")
         << endl;

    cout << "Binary Search Tree: "
         << (bst.search(100002) == nullptr ? "Record Deleted" : "Record Exists")
         << endl;


    // =========================================
    // FINAL RECORDS
    // =========================================

    cout << "\n========== FINAL DYNAMIC ARRAY ==========\n";

    array.displayAll();


    cout << "\n========== FINAL SINGLY LINKED LIST ==========\n";

    list.displayAll();


    cout << "\n========== FINAL BINARY SEARCH TREE ==========\n";

    bst.displayAll();


    // =========================================
    // FINAL COMPARISON
    // =========================================

    cout << "\n========== FINAL COMPARISON ==========\n";

    cout << "Dynamic Array Records: "
         << array.getSize() << endl;

    cout << "Singly Linked List Records: "
         << list.getSize() << endl;

    cout << "Binary Search Tree Records: "
         << bst.getSize() << endl;


    cout << "\n========== ALL TESTS COMPLETED ==========\n";

    return 0;
}
