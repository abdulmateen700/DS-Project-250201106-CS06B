
#include <iostream>
#include <limits>

#include "SolarRecord.h"
#include "DynamicArray.h"
#include "SinglyLinkedList.h"
#include "BinarySearchTree.h"
#include "Dataset.h"
#include "Testing.h"
#include "Benchmark.h"
#include "StressTesting.h"

using namespace std;

void showMenu()
{
    cout << "\n====================================\n";
    cout << "       SOLARLOG MANAGEMENT\n";
    cout << "====================================\n";

    cout << "1. Generate Datasets\n";
    cout << "2. Run Correctness Tests\n";
    cout << "3. Run Benchmark\n";
    cout << "4. Run Stress Testing\n";
    cout << "5. Run Complete Testing\n";
    cout << "0. Exit\n";

    cout << "====================================\n";
    cout << "Enter choice: ";
}

int main()
{
    int choice;

    do
    {
        showMenu();

        if (!(cin >> choice))
        {
            cout << "Invalid input. Enter a number.\n";

            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            choice = -1;
            continue;
        }

        switch (choice)
        {
            case 1:
                Dataset::generateAllDatasets();
                break;

            case 2:
                runAllTests();
                break;

            case 3:
                Benchmark::runAll();
                break;

            case 4:
                StressTesting::runAll();
                break;

            case 5:
                cout << "\n--- CORRECTNESS TESTS ---\n";
                runAllTests();

                cout << "\n--- STRESS TESTS ---\n";
                StressTesting::runAll();

                cout << "\n--- BENCHMARK ---\n";
                Benchmark::runAll();
                break;

            case 0:
                cout << "\nSolarLog closed successfully.\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
