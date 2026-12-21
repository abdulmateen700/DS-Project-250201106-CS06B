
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

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#pragma comment(lib, "Psapi.lib")
#endif

using namespace std;

class Benchmark
{
private:

    static const int OPERATIONS = 10000;
    static const int REPETITIONS = 5;

    struct Operation
    {
        char type;
        int id;
        SolarRecord record;
        bool expected;
    };

    struct Results
    {
        double insertTime = 0;
        double searchTime = 0;
        double updateTime = 0;
        double deleteTime = 0;

        int successful = 0;
        int rejected = 0;
        int unexpected = 0;

        double memoryMB = -1;
    };

    static SolarRecord createRecord(int id, mt19937& gen)
    {
        uniform_int_distribution<int> panel(1, 500);
        uniform_real_distribution<double> energy(0.0, 8.0);
        uniform_real_distribution<double> voltage(30.0, 45.0);

        const string statuses[] =
        {
            "Normal", "Warning", "Offline"
        };

        uniform_int_distribution<int> status(0, 2);

        SolarRecord r;

        r.recordID = id;
        r.panelID = panel(gen);
        r.date = "2026-11-15";
        r.energyKWh = energy(gen);
        r.voltage = voltage(gen);
        r.status = statuses[status(gen)];

        return r;
    }

    static bool loadDataset(
        const string& filename,
        vector<SolarRecord>& records)
    {
        ifstream file(filename.c_str());

        if (!file.is_open())
        {
            cout << "Cannot open: " << filename << endl;
            return false;
        }

        string line;

        if (!getline(file, line))
            return false;

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line != "recordID,panelID,date,energyKWh,voltage,status")
        {
            cout << "Invalid CSV header: " << filename << endl;
            return false;
        }

        while (getline(file, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            if (line.empty())
                continue;

            SolarRecord r;

            if (!Dataset::parseRecord(line, r))
            {
                cout << "Invalid CSV record in " << filename << endl;
                return false;
            }

            records.push_back(r);
        }

        return !file.bad();
    }

    static vector<Operation> createWorkload(
        const vector<SolarRecord>& records,
        unsigned int seed)
    {
        vector<Operation> operations;
        vector<int> activeIDs;

        mt19937 gen(seed);

        for (const SolarRecord& r : records)
            activeIDs.push_back(r.recordID);

        int nextID = 1000000;

        operations.reserve(OPERATIONS);

        for (int i = 0; i < OPERATIONS; i++)
        {
            Operation op{};

            int type = i % 100;

            // 40% SEARCH
            if (type < 40)
            {
                op.type = 'S';

                if (i % 2 == 0)
                {
                    uniform_int_distribution<int> pick(
                        0, static_cast<int>(activeIDs.size()) - 1
                    );

                    op.id = activeIDs[pick(gen)];
                    op.expected = true;
                }
                else
                {
                    op.id = 2100000000 + i;
                    op.expected = false;
                }
            }

            // 25% INSERT
            else if (type < 65)
            {
                op.type = 'I';

                if (i % 2 == 0)
                {
                    op.id = nextID++;
                    op.record = createRecord(op.id, gen);
                    op.expected = true;

                    activeIDs.push_back(op.id);
                }
                else
                {
                    uniform_int_distribution<int> pick(
                        0, static_cast<int>(activeIDs.size()) - 1
                    );

                    op.id = activeIDs[pick(gen)];
                    op.record = createRecord(op.id, gen);
                    op.expected = false;
                }
            }

            // 20% UPDATE
            else if (type < 85)
            {
                op.type = 'U';

                if (i % 2 == 0)
                {
                    uniform_int_distribution<int> pick(
                        0, static_cast<int>(activeIDs.size()) - 1
                    );

                    op.id = activeIDs[pick(gen)];
                    op.expected = true;
                }
                else
                {
                    op.id = 2100000000 + i;
                    op.expected = false;
                }

                op.record = createRecord(op.id, gen);
            }

            // 15% DELETE
            else
            {
                op.type = 'D';

                if (i % 2 == 0)
                {
                    uniform_int_distribution<int> pick(
                        0, static_cast<int>(activeIDs.size()) - 1
                    );

                    int index = pick(gen);

                    op.id = activeIDs[index];
                    op.expected = true;

                    activeIDs[index] = activeIDs.back();
                    activeIDs.pop_back();
                }
                else
                {
                    op.id = 2100000000 + i;
                    op.expected = false;
                }
            }

            operations.push_back(op);
        }

        return operations;
    }

    static double getProcessMemoryMB()
    {
#ifdef _WIN32
        PROCESS_MEMORY_COUNTERS_EX memory;

        ZeroMemory(&memory, sizeof(memory));

        memory.cb = sizeof(memory);

        if (GetProcessMemoryInfo(
            GetCurrentProcess(),
            reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory),
            sizeof(memory)))
        {
            return memory.WorkingSetSize / (1024.0 * 1024.0);
        }
#endif

        return -1.0;
    }

    template <typename Structure>
    static bool runStructure(
        const string& name,
        const vector<SolarRecord>& records,
        const vector<Operation>& operations,
        int datasetSize,
        int repetition,
        ofstream& output)
    {
        Structure ds;

        Results result;

        using Clock = chrono::steady_clock;

        cout << "\nTesting " << name
             << " | Dataset: " << datasetSize
             << " | Run: " << repetition << endl;

        // Load initial records (outside operation timings).
        for (const SolarRecord& r : records)
        {
            if (!ds.insert(r))
            {
                cout << "Initial loading failed!\n";
                return false;
            }
        }

        if (ds.getSize() != datasetSize)
            return false;

        result.memoryMB = getProcessMemoryMB();

        // Replay exactly the same operations.
        for (const Operation& op : operations)
        {
            bool actual = false;

            Clock::time_point start = Clock::now();

            switch (op.type)
            {
                case 'I':
                    actual = ds.insert(op.record);
                    break;

                case 'S':
                    actual = (ds.search(op.id) != nullptr);
                    break;

                case 'U':
                    actual = ds.update(op.id, op.record);
                    break;

                case 'D':
                    actual = ds.remove(op.id);
                    break;
            }

            Clock::time_point finish = Clock::now();

            double elapsed =
                chrono::duration<double, milli>(
                    finish - start
                ).count();

            switch (op.type)
            {
                case 'I':
                    result.insertTime += elapsed;
                    break;

                case 'S':
                    result.searchTime += elapsed;
                    break;

                case 'U':
                    result.updateTime += elapsed;
                    break;

                case 'D':
                    result.deleteTime += elapsed;
                    break;
            }

            if (actual == op.expected)
            {
                if (actual)
                    result.successful++;
                else
                    result.rejected++;
            }
            else
            {
                result.unexpected++;
            }
        }

        double totalTime =
            result.insertTime +
            result.searchTime +
            result.updateTime +
            result.deleteTime;

        bool passed = (result.unexpected == 0);

        cout << fixed << setprecision(4);

        cout << "Insertion: " << result.insertTime << " ms\n";
        cout << "Search: " << result.searchTime << " ms\n";
        cout << "Update: " << result.updateTime << " ms\n";
        cout << "Deletion: " << result.deleteTime << " ms\n";

        cout << "Successful operations: "
             << result.successful << endl;

        cout << "Expected rejections: "
             << result.rejected << endl;

        cout << "Unexpected failures: "
             << result.unexpected << endl;

        cout << "Total time: " << totalTime << " ms\n";

        cout << "Process working set: "
             << result.memoryMB << " MB\n";

        cout << "Run status: "
             << (passed ? "PASS" : "FAIL") << endl;

        output
            << name << ","
            << datasetSize << ","
            << repetition << ","
            << result.insertTime << ","
            << result.searchTime << ","
            << result.updateTime << ","
            << result.deleteTime << ","
            << totalTime << ","
            << result.memoryMB << ","
            << OPERATIONS << ","
            << result.successful << ","
            << result.rejected << ","
            << result.unexpected << ","
            << (passed ? "PASS" : "FAIL")
            << "\n";

        return passed;
    }

    static bool runDataset(
        const string& filename,
        int size,
        ofstream& output)
    {
        vector<SolarRecord> records;

        if (!loadDataset(filename, records))
            return false;

        if (static_cast<int>(records.size()) != size)
        {
            cout << "Dataset size mismatch: " << filename << endl;
            return false;
        }

        bool allPassed = true;

        for (int repetition = 1;
             repetition <= REPETITIONS;
             repetition++)
        {
            // Identical workload for all structures in this repetition.
            vector<Operation> operations =
                createWorkload(records, 54321 + repetition);

            {
                if (!runStructure<DynamicArray>(
                    "Dynamic Array", records, operations,
                    size, repetition, output))
                    allPassed = false;
            }

            {
                if (!runStructure<SinglyLinkedList>(
                    "Singly Linked List", records, operations,
                    size, repetition, output))
                    allPassed = false;
            }

            {
                if (!runStructure<BinarySearchTree>(
                    "Binary Search Tree", records, operations,
                    size, repetition, output))
                    allPassed = false;
            }
        }

        return allPassed;
    }

public:

    static void runAll()
    {
        ofstream output(
            "benchmark_results.csv",
            ios::out | ios::trunc
        );

        if (!output.is_open())
        {
            cout << "Cannot create benchmark_results.csv\n";
            return;
        }

        output
            << "Structure,DatasetSize,Run,"
            << "Insertion_ms,Search_ms,Update_ms,"
            << "Deletion_ms,Total_ms,ProcessWorkingSet_MB,"
            << "Operations,SuccessfulOperations,"
            << "ExpectedRejections,UnexpectedFailures,RunStatus\n";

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
            cout << "ALL BENCHMARK RUNS PASSED!\n";
        else
            cout << "BENCHMARK FINISHED WITH ERRORS!\n";

        cout << "Results: benchmark_results.csv\n";
        cout << "Expected rows: 60\n";
        cout << "========================================\n";
    }
};

#endif
