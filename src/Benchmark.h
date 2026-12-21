
#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <limits>

#include "SolarRecord.h"
#include "Dataset.h"
#include "DynamicArray.h"
#include "SinglyLinkedList.h"
#include "BinarySearchTree.h"

using namespace std;

class Benchmark
{
private:

    static const int OPERATIONS = 1000;

    struct OperationStats
    {
        double totalMs;
        double averageUs;
        double minimumUs;
        double maximumUs;
        int successful;
        int failed;

        OperationStats()
        {
            totalMs = 0;
            averageUs = 0;
            minimumUs = 0;
            maximumUs = 0;
            successful = 0;
            failed = 0;
        }
    };

    // Check record existence
    static bool exists(DynamicArray& ds, int id)
    {
        return ds.search(id) != nullptr;
    }

    static bool exists(SinglyLinkedList& ds, int id)
    {
        return ds.search(id) != nullptr;
    }

    static bool exists(BinarySearchTree& ds, int id)
    {
        return ds.search(id) != nullptr;
    }

    // Measure individual operations
    template <typename Function>
    static OperationStats measureOperations(Function operation)
    {
        using Clock = chrono::steady_clock;

        OperationStats stats;

        vector<double> times;
        times.reserve(OPERATIONS);

        for (int i = 0; i < OPERATIONS; i++)
        {
            Clock::time_point start = Clock::now();

            bool result = operation(i);

            Clock::time_point finish = Clock::now();

            double elapsed =
                chrono::duration<double, micro>(
                    finish - start
                ).count();

            times.push_back(elapsed);

            if (result)
                stats.successful++;
            else
                stats.failed++;
        }

        if (!times.empty())
        {
            double total = 0;

            stats.minimumUs = numeric_limits<double>::max();
            stats.maximumUs = 0;

            for (size_t i = 0; i < times.size(); i++)
            {
                total += times[i];

                if (times[i] < stats.minimumUs)
                    stats.minimumUs = times[i];

                if (times[i] > stats.maximumUs)
                    stats.maximumUs = times[i];
            }

            stats.averageUs = total / times.size();
            stats.totalMs = total / 1000.0;
        }

        return stats;
    }

    // Load CSV in the same shuffled order
    template <typename Structure>
    static bool loadDataset(
        const string& filename,
        Structure& ds,
        int& loaded,
        int& rejected)
    {
        ifstream file(filename.c_str());

        loaded = 0;
        rejected = 0;

        if (!file.is_open())
        {
            cout << "Cannot open dataset: "
                 << filename << endl;
            return false;
        }

        string line;

        if (!getline(file, line))
        {
            cout << "Dataset is empty!" << endl;
            return false;
        }

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line !=
            "recordID,panelID,date,energyKWh,voltage,status")
        {
            cout << "Invalid CSV header!" << endl;
            return false;
        }

        vector<SolarRecord> records;

        while (getline(file, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            if (line.empty())
                continue;

            SolarRecord record;

            if (!Dataset::parseRecord(line, record))
            {
                rejected++;
                continue;
            }

            records.push_back(record);
        }

        if (file.bad())
        {
            cout << "Error reading dataset!" << endl;
            return false;
        }

        file.close();

        mt19937 generator(12345);

        shuffle(
            records.begin(),
            records.end(),
            generator
        );

        for (size_t i = 0; i < records.size(); i++)
        {
            if (ds.insert(records[i]))
                loaded++;
            else
                rejected++;
        }

        return true;
    }

    // Create a valid test record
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

    // Print operation statistics
    static void displayStats(
        const string& name,
        const OperationStats& stats)
    {
        cout << "\n" << name << endl;

        cout << "Total Time: "
             << stats.totalMs << " ms" << endl;

        cout << "Average: "
             << stats.averageUs << " microseconds" << endl;

        cout << "Minimum: "
             << stats.minimumUs << " microseconds" << endl;

        cout << "Maximum: "
             << stats.maximumUs << " microseconds" << endl;

        cout << "Successful: "
             << stats.successful << endl;

        cout << "Failed: "
             << stats.failed << endl;
    }

    // Save one structure's results
    static void saveStats(
        ofstream& output,
        const string& name,
        int datasetSize,
        int loaded,
        int rejected,
        const OperationStats& insertion,
        const OperationStats& searching,
        const OperationStats& updating,
        const OperationStats& deletion)
    {
        output << name << ","
               << datasetSize << ","
               << loaded << ","
               << rejected << ",";

        const OperationStats* stats[] =
        {
            &insertion,
            &searching,
            &updating,
            &deletion
        };

        for (int i = 0; i < 4; i++)
        {
            output << stats[i]->totalMs << ","
                   << stats[i]->averageUs << ","
                   << stats[i]->minimumUs << ","
                   << stats[i]->maximumUs << ","
                   << stats[i]->successful << ","
                   << stats[i]->failed;

            if (i != 3)
                output << ",";
        }

        output << "\n";
    }

    // Benchmark one structure
    template <typename Structure>
    static bool testStructure(
        const string& name,
        const string& filename,
        int datasetSize,
        Structure& ds,
        ofstream& output)
    {
        cout << "\n====================================\n";
        cout << "Testing: " << name << endl;
        cout << "====================================\n";

        int loaded = 0;
        int rejected = 0;

        if (!loadDataset(
            filename, ds, loaded, rejected))
        {
            cout << "Dataset loading failed!" << endl;
            return false;
        }

        cout << "Loaded Records: " << loaded << endl;
        cout << "Rejected Records: " << rejected << endl;

        if (loaded != datasetSize)
        {
            cout << "Dataset size verification FAILED!"
                 << endl;
            return false;
        }

        // INSERTION
        OperationStats insertion =
            measureOperations(
                [&](int i)
                {
                    SolarRecord record =
                        createRecord(300001 + i);

                    return ds.insert(record);
                }
            );

        // SEARCHING
        OperationStats searching =
            measureOperations(
                [&](int i)
                {
                    int id;

                    if (i % 2 == 0)
                        id = 100001 +
                             ((i * 97) % datasetSize);
                    else
                        id = 900000 + i;

                    return exists(ds, id);
                }
            );

        // UPDATING
        OperationStats updating =
            measureOperations(
                [&](int i)
                {
                    int id = 100001 +
                             ((i * 97) % datasetSize);

                    SolarRecord record =
                        createRecord(id);

                    return ds.update(id, record);
                }
            );

        // DELETION
        OperationStats deletion =
            measureOperations(
                [&](int i)
                {
                    return ds.remove(300001 + i);
                }
            );

        cout << fixed << setprecision(4);

        displayStats("INSERTION", insertion);
        displayStats("SEARCHING", searching);
        displayStats("UPDATING", updating);
        displayStats("DELETION", deletion);

        // Save results
        saveStats(
            output,
            name,
            datasetSize,
            loaded,
            rejected,
            insertion,
            searching,
            updating,
            deletion
        );

        bool success =
            insertion.failed == 0 &&
            searching.successful == OPERATIONS / 2 &&
            searching.failed == OPERATIONS / 2 &&
            updating.failed == 0 &&
            deletion.failed == 0;

        cout << "\nStructure Test: "
             << (success ? "PASSED" : "FAILED")
             << endl;

        return success;
    }

    // Run all structures for one dataset
    static bool runDataset(
        const string& filename,
        int size,
        ofstream& output)
    {
        bool success = true;

        {
            DynamicArray array;

            if (!testStructure(
                "Dynamic Array",
                filename,
                size,
                array,
                output))
                success = false;
        }

        {
            SinglyLinkedList list;

            if (!testStructure(
                "Singly Linked List",
                filename,
                size,
                list,
                output))
                success = false;
        }

        {
            BinarySearchTree tree;

            if (!testStructure(
                "Binary Search Tree",
                filename,
                size,
                tree,
                output))
                success = false;
        }

        return success;
    }

public:

    static void runAll()
    {
        ofstream output(
            "benchmark_results.csv"
        );

        if (!output.is_open())
        {
            cout << "Cannot create benchmark CSV!" << endl;
            return;
        }

        output
            << "Structure,DatasetSize,Loaded,Rejected,"

            << "Insertion_Total_ms,Insertion_Average_us,"
            << "Insertion_Min_us,Insertion_Max_us,"
            << "Insertion_Success,Insertion_Failed,"

            << "Search_Total_ms,Search_Average_us,"
            << "Search_Min_us,Search_Max_us,"
            << "Search_Success,Search_Failed,"

            << "Update_Total_ms,Update_Average_us,"
            << "Update_Min_us,Update_Max_us,"
            << "Update_Success,Update_Failed,"

            << "Deletion_Total_ms,Deletion_Average_us,"
            << "Deletion_Min_us,Deletion_Max_us,"
            << "Deletion_Success,Deletion_Failed\n";

        cout << "\n====================================\n";
        cout << "       SOLARLOG BENCHMARK SYSTEM\n";
        cout << "====================================\n";

        bool success = true;

        if (!runDataset(
            "solar_10000.csv", 10000, output))
            success = false;

        if (!runDataset(
            "solar_25000.csv", 25000, output))
            success = false;

        if (!runDataset(
            "solar_50000.csv", 50000, output))
            success = false;

        if (!runDataset(
            "solar_100000.csv", 100000, output))
            success = false;

        output.close();

        cout << "\n====================================\n";

        if (success)
            cout << "ALL BENCHMARK TESTS PASSED!\n";
        else
            cout << "SOME BENCHMARK TESTS FAILED!\n";

        cout << "Results: benchmark_results.csv\n";
        cout << "====================================\n";
    }
};

#endif
