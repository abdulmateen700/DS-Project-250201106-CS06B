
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
    static const int REPEATS = 5;

    // =========================================
    // CHECK RECORD EXISTENCE
    // =========================================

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

    // =========================================
    // CREATE TEST RECORD
    // =========================================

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

    // =========================================
    // LOAD CSV DATASET
    // =========================================

    template <typename Structure>
    static bool loadDataset(
        const string& filename,
        Structure& ds,
        int& loaded,
        unsigned int seed)
    {
        ifstream file(filename.c_str());

        loaded = 0;

        if (!file.is_open())
        {
            cout << "Cannot open: " << filename << endl;
            return false;
        }

        string line;

        if (!getline(file, line))
        {
            cout << "Empty dataset!" << endl;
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
                cout << "Invalid CSV record!" << endl;
                return false;
            }

            records.push_back(record);
        }

        if (file.bad())
        {
            cout << "CSV reading error!" << endl;
            return false;
        }

        file.close();

        mt19937 generator(seed);

        shuffle(
            records.begin(),
            records.end(),
            generator
        );

        for (size_t i = 0; i < records.size(); i++)
        {
            if (!ds.insert(records[i]))
            {
                cout << "Dataset insertion failed!" << endl;
                return false;
            }

            loaded++;
        }

        return true;
    }

    // =========================================
    // TEST ONE DATA STRUCTURE
    // =========================================

    template <typename Structure>
    static bool testStructure(
        const string& name,
        const string& filename,
        int datasetSize,
        int repeat,
        Structure& ds,
        ofstream& output)
    {
        typedef chrono::steady_clock Clock;

        cout << "\n------------------------------------\n";
        cout << "Structure: " << name << endl;
        cout << "Dataset Size: " << datasetSize << endl;
        cout << "Repeat: " << repeat << endl;

        int loaded = 0;

        if (!loadDataset(
            filename,
            ds,
            loaded,
            12345 + repeat))
        {
            return false;
        }

        if (loaded != datasetSize)
        {
            cout << "Incorrect loaded record count!" << endl;
            return false;
        }

        cout << "Records Loaded: " << loaded << endl;

        double insertionTime = 0;
        double searchTime = 0;
        double updateTime = 0;
        double deletionTime = 0;

        int successfulInserts = 0;
        int failedInserts = 0;

        int successfulSearches = 0;
        int failedSearches = 0;

        int successfulUpdates = 0;
        int failedUpdates = 0;

        int successfulDeletes = 0;
        int failedDeletes = 0;

        Clock::time_point start;
        Clock::time_point finish;

        // =====================================
        // 1. INSERTION TEST
        // =====================================

        start = Clock::now();

        for (int i = 0; i < OPERATIONS; i++)
        {
            SolarRecord record =
                createRecord(300001 + i);

            if (ds.insert(record))
                successfulInserts++;
            else
                failedInserts++;
        }

        finish = Clock::now();

        insertionTime =
            chrono::duration<double, milli>(
                finish - start).count();

        // =====================================
        // 2. SEARCH TEST
        // 500 EXISTING + 500 MISSING
        // =====================================

        start = Clock::now();

        for (int i = 0; i < OPERATIONS; i++)
        {
            int id;

            if (i % 2 == 0)
                id = 100001 + (i % datasetSize);
            else
                id = 900000 + i;

            if (exists(ds, id))
                successfulSearches++;
            else
                failedSearches++;
        }

        finish = Clock::now();

        searchTime =
            chrono::duration<double, milli>(
                finish - start).count();

        // =====================================
        // 3. UPDATE TEST
        // 1000 EXISTING + 1000 MISSING
        // =====================================

        start = Clock::now();

        for (int i = 0; i < OPERATIONS; i++)
        {
            int id = 100001 + (i % datasetSize);

            SolarRecord record = createRecord(id);

            if (ds.update(id, record))
                successfulUpdates++;
            else
                failedUpdates++;
        }

        for (int i = 0; i < OPERATIONS; i++)
        {
            int id = 900000 + i;

            SolarRecord record = createRecord(id);

            if (ds.update(id, record))
                successfulUpdates++;
            else
                failedUpdates++;
        }

        finish = Clock::now();

        updateTime =
            chrono::duration<double, milli>(
                finish - start).count();

        // =====================================
        // 4. DELETION TEST
        // 1000 EXISTING + 1000 MISSING
        // =====================================

        start = Clock::now();

        // Delete the records inserted during
        // the insertion test.

        for (int i = 0; i < OPERATIONS; i++)
        {
            int id = 300001 + i;

            if (ds.remove(id))
                successfulDeletes++;
            else
                failedDeletes++;
        }

        // Try deleting records that do not exist.

        for (int i = 0; i < OPERATIONS; i++)
        {
            int id = 900000 + i;

            if (ds.remove(id))
                successfulDeletes++;
            else
                failedDeletes++;
        }

        finish = Clock::now();

        deletionTime =
            chrono::duration<double, milli>(
                finish - start).count();

        // =====================================
        // DISPLAY RESULTS
        // =====================================

        cout << fixed << setprecision(4);

        cout << "\nInsertion: "
             << insertionTime << " ms";

        cout << "\nSearch: "
             << searchTime << " ms";

        cout << "\nUpdate: "
             << updateTime << " ms";

        cout << "\nDeletion: "
             << deletionTime << " ms";

        cout << "\nSuccessful Inserts: "
             << successfulInserts;

        cout << "\nFailed Inserts: "
             << failedInserts;

        cout << "\nSuccessful Searches: "
             << successfulSearches;

        cout << "\nFailed Searches: "
             << failedSearches;

        cout << "\nSuccessful Updates: "
             << successfulUpdates;

        cout << "\nFailed Updates: "
             << failedUpdates;

        cout << "\nSuccessful Deletions: "
             << successfulDeletes;

        cout << "\nFailed Deletions: "
             << failedDeletes << endl;

        // =====================================
        // SAVE CSV RESULTS
        // =====================================

        output << name << ","
               << datasetSize << ","
               << repeat << ","

               << insertionTime << ","
               << searchTime << ","
               << updateTime << ","
               << deletionTime << ","

               << successfulInserts << ","
               << failedInserts << ","

               << successfulSearches << ","
               << failedSearches << ","

               << successfulUpdates << ","
               << failedUpdates << ","

               << successfulDeletes << ","
               << failedDeletes << "\n";

        output.flush();

        return true;
    }

    // =========================================
    // RUN ONE DATASET
    // =========================================

    static bool runDataset(
        const string& filename,
        int size,
        ofstream& output)
    {
        bool overallSuccess = true;

        for (int repeat = 1; repeat <= REPEATS; repeat++)
        {
            {
                DynamicArray array;

                if (!testStructure(
                    "Dynamic Array",
                    filename,
                    size,
                    repeat,
                    array,
                    output))
                {
                    overallSuccess = false;
                }
            }

            {
                SinglyLinkedList list;

                if (!testStructure(
                    "Singly Linked List",
                    filename,
                    size,
                    repeat,
                    list,
                    output))
                {
                    overallSuccess = false;
                }
            }

            {
                BinarySearchTree bst;

                if (!testStructure(
                    "Binary Search Tree",
                    filename,
                    size,
                    repeat,
                    bst,
                    output))
                {
                    overallSuccess = false;
                }
            }
        }

        return overallSuccess;
    }

public:

    // =========================================
    // RUN COMPLETE BENCHMARK
    // =========================================

    static void runAll()
    {
        ofstream output("benchmark_results.csv");

        if (!output.is_open())
        {
            cout << "Cannot create benchmark CSV!" << endl;
            return;
        }

        output
            << "Structure,"
            << "DatasetSize,"
            << "Repeat,"
            << "Insertion_ms,"
            << "Search_ms,"
            << "Update_ms,"
            << "Deletion_ms,"
            << "SuccessfulInserts,"
            << "FailedInserts,"
            << "SuccessfulSearches,"
            << "FailedSearches,"
            << "SuccessfulUpdates,"
            << "FailedUpdates,"
            << "SuccessfulDeletes,"
            << "FailedDeletes\n";

        cout << "\n========================================\n";
        cout << "       SOLARLOG BENCHMARK SYSTEM\n";
        cout << "========================================\n";

        bool success = true;

        if (!runDataset("solar_10000.csv", 10000, output))
            success = false;

        if (!runDataset("solar_25000.csv", 25000, output))
            success = false;

        if (!runDataset("solar_50000.csv", 50000, output))
            success = false;

        if (!runDataset("solar_100000.csv", 100000, output))
            success = false;

        output.close();

        cout << "\n========================================\n";

        if (success)
            cout << "BENCHMARK COMPLETED SUCCESSFULLY!\n";
        else
            cout << "BENCHMARK COMPLETED WITH SOME ERRORS!\n";

        cout << "Results saved in benchmark_results.csv\n";
        cout << "Expected benchmark rows: 60\n";

        cout << "========================================\n";
    }
};

#endif
