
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

    // =====================================
    // CHECK RECORD EXISTENCE
    // =====================================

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

    // =====================================
    // LOAD DATASET IN SHUFFLED ORDER
    // =====================================

    template <typename Structure>
    static bool loadDataset(
        const string& filename,
        Structure& ds,
        int& loaded)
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
            return false;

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
            return false;

        file.close();

        // Same shuffled order for all structures

        mt19937 generator(12345);

        shuffle(
            records.begin(),
            records.end(),
            generator
        );

        for (size_t i = 0; i < records.size(); i++)
        {
            if (!ds.insert(records[i]))
                return false;

            loaded++;
        }

        return true;
    }

    // =====================================
    // CREATE TEST RECORD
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
    // BENCHMARK ONE STRUCTURE
    // =====================================

    template <typename Structure>

    static bool testStructure(
        const string& name,
        const string& filename,
        int datasetSize,
        Structure& ds,
        ofstream& output)
    {
        using Clock = chrono::steady_clock;

        cout << "\nTesting: " << name << endl;

        int loaded = 0;

        if (!loadDataset(filename, ds, loaded))
        {
            cout << "Dataset loading failed!" << endl;
            return false;
        }

        if (loaded != datasetSize)
        {
            cout << "Incorrect number of loaded records!" << endl;
            return false;
        }

        cout << "Records Loaded: " << loaded << endl;

        double insertionTime;
        double searchTime;
        double updateTime;
        double deletionTime;

        Clock::time_point start;
        Clock::time_point finish;

        // =================================
        // INSERTION
        // =================================

        start = Clock::now();

        for (int i = 0; i < OPERATIONS; i++)
        {
            SolarRecord record = createRecord(300001 + i);

            ds.insert(record);
        }

        finish = Clock::now();

        insertionTime =
            chrono::duration<double, milli>(
                finish - start
            ).count();

        // =================================
        // SEARCHING
        // =================================

        int successfulSearches = 0;

        start = Clock::now();

        for (int i = 0; i < OPERATIONS; i++)
        {
            int id;

            if (i % 2 == 0)
                id = 100001 + (i * 97) % datasetSize;
            else
                id = 900000 + i;

            if (exists(ds, id))
                successfulSearches++;
        }

        finish = Clock::now();

        searchTime =
            chrono::duration<double, milli>(
                finish - start
            ).count();

        // =================================
        // UPDATING
        // =================================

        int successfulUpdates = 0;

        start = Clock::now();

        for (int i = 0; i < OPERATIONS; i++)
        {
            int id = 100001 + (i % datasetSize);

            SolarRecord record = createRecord(id);

            if (ds.update(id, record))
                successfulUpdates++;
        }

        finish = Clock::now();

        updateTime =
            chrono::duration<double, milli>(
                finish - start
            ).count();

        // =================================
        // DELETION
        // =================================

        int successfulDeletes = 0;

        start = Clock::now();

        for (int i = 0; i < OPERATIONS; i++)
        {
            if (ds.remove(300001 + i))
                successfulDeletes++;
        }

        finish = Clock::now();

        deletionTime =
            chrono::duration<double, milli>(
                finish - start
            ).count();

        // =================================
        // DISPLAY RESULTS
        // =================================

        cout << fixed << setprecision(4);

        cout << "\nInsertion: " << insertionTime << " ms";

        cout << "\nSearching: " << searchTime << " ms";

        cout << "\nUpdating: " << updateTime << " ms";

        cout << "\nDeletion: " << deletionTime << " ms";

        cout << "\nSuccessful Searches: "
             << successfulSearches;

        cout << "\nSuccessful Updates: "
             << successfulUpdates;

        cout << "\nSuccessful Deletions: "
             << successfulDeletes << endl;

        // =================================
        // SAVE RESULTS
        // =================================

        output << name << ","
               << datasetSize << ","
               << insertionTime << ","
               << searchTime << ","
               << updateTime << ","
               << deletionTime << ","
               << successfulSearches << ","
               << successfulUpdates << ","
               << successfulDeletes << "\n";

        return true;
    }

    // =====================================
    // RUN ALL THREE STRUCTURES
    // =====================================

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
            BinarySearchTree bst;

            if (!testStructure(
                "Binary Search Tree",
                filename,
                size,
                bst,
                output))
                success = false;
        }

        return success;
    }

public:

    // =====================================
    // MAIN BENCHMARK FUNCTION
    // =====================================

    static void runAll()
    {
        ofstream output("benchmark_results.csv");

        if (!output.is_open())
        {
            cout << "Cannot create benchmark CSV!" << endl;
            return;
        }

        output << "Structure,"
               << "DatasetSize,"
               << "Insertion_ms,"
               << "Search_ms,"
               << "Update_ms,"
               << "Deletion_ms,"
               << "SuccessfulSearches,"
               << "SuccessfulUpdates,"
               << "SuccessfulDeletes\n";

        cout << "\n====================================\n";
        cout << "       SOLARLOG BENCHMARK\n";
        cout << "====================================\n";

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

        if (success)
            cout << "\nBENCHMARK COMPLETED SUCCESSFULLY!\n";
        else
            cout << "\nBENCHMARK COMPLETED WITH ERRORS!\n";

        cout << "Results saved in benchmark_results.csv\n";
    }

};

#endif