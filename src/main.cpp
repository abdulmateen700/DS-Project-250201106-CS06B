
#include "DynamicArray.h"

int main()
{
    DynamicArray array;

    SolarRecord r1 = {
        100001, 24, "2026-11-03", 4.75, 38.2, "Normal"
    };

    SolarRecord r2 = {
        100002, 18, "2026-11-04", 3.90, 37.6, "Normal"
    };

    SolarRecord r3 = {
        100003, 15, "2026-11-05", 5.20, 39.1, "Warning"
    };

    cout << "Inserting Records:" << endl;

    cout << array.insert(r1) << endl;
    cout << array.insert(r2) << endl;
    cout << array.insert(r3) << endl;

    cout << "\nArray Size: " << array.getSize() << endl;
    cout << "Array Capacity: " << array.getCapacity() << endl;

    cout << "\nSearching Record 100002:" << endl;

    SolarRecord* found = array.search(100002);

    if (found != nullptr)
        displayRecord(*found);
    else
        cout << "Record Not Found!" << endl;

    cout << "\nDeleting Record 100001:" << endl;

    if (array.remove(100001))
        cout << "Record Deleted Successfully!" << endl;
    else
        cout << "Record Not Found!" << endl;

    cout << "\nFinal Records:" << endl;

    array.displayAll();

    return 0;
}
