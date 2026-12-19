#include "DynamicArray.h"
#include "SinglyLinkedList.h"

int main()
{
    // Create both data structures
    DynamicArray array;
    SinglyLinkedList list;


    // Create sample records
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
    // INSERT RECORDS
    // =========================================

    cout << "\n========== INSERTION ==========\n";

    cout << "\nDynamic Array:\n";

    cout << array.insert(r1) << endl;
    cout << array.insert(r2) << endl;
    cout << array.insert(r3) << endl;


    cout << "\nSingly Linked List:\n";

    cout << list.insert(r1) << endl;
    cout << list.insert(r2) << endl;
    cout << list.insert(r3) << endl;


    // =========================================
    // DISPLAY SIZES
    // =========================================

    cout << "\n========== RECORD COUNTS ==========\n";

    cout << "Dynamic Array Size: "
         << array.getSize() << endl;

    cout << "Singly Linked List Size: "
         << list.getSize() << endl;


    // =========================================
    // SEARCH RECORD
    // =========================================

    cout << "\n========== SEARCHING ==========\n";

    cout << "\nSearching Record 100002 in Dynamic Array:\n";

    SolarRecord* foundArray = array.search(100002);

    if (foundArray != nullptr)
        displayRecord(*foundArray);
    else
        cout << "Record Not Found!" << endl;


    cout << "\nSearching Record 100002 in Linked List:\n";

    SolarRecord* foundList = list.search(100002);

    if (foundList != nullptr)
        displayRecord(*foundList);
    else
        cout << "Record Not Found!" << endl;


    // =========================================
    // UPDATE RECORD
    // =========================================

    cout << "\n========== UPDATING ==========\n";

    SolarRecord updatedRecord = {
        100002, 30, "2026-11-06", 5.50, 39.5, "Normal"
    };

    cout << "\nDynamic Array Update: ";

    if (array.update(100002, updatedRecord))
        cout << "Successful!" << endl;
    else
        cout << "Failed!" << endl;


    cout << "Singly Linked List Update: ";

    if (list.update(100002, updatedRecord))
        cout << "Successful!" << endl;
    else
        cout << "Failed!" << endl;


    // =========================================
    // DELETE RECORD
    // =========================================

    cout << "\n========== DELETION ==========\n";

    cout << "\nDynamic Array: ";

    if (array.remove(100001))
        cout << "Record Deleted Successfully!" << endl;
    else
        cout << "Record Not Found!" << endl;


    cout << "Singly Linked List: ";

    if (list.remove(100001))
        cout << "Record Deleted Successfully!" << endl;
    else
        cout << "Record Not Found!" << endl;


    // =========================================
    // FINAL RECORDS
    // =========================================

    cout << "\n========== FINAL DYNAMIC ARRAY ==========\n";

    array.displayAll();


    cout << "\n========== FINAL SINGLY LINKED LIST ==========\n";

    list.displayAll();


    // =========================================
    // FINAL SIZE COMPARISON
    // =========================================

    cout << "\n========== FINAL COMPARISON ==========\n";

    cout << "Dynamic Array Records: "
         << array.getSize() << endl;

    cout << "Singly Linked List Records: "
         << list.getSize() << endl;


    return 0;
}