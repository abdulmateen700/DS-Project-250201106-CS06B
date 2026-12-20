
#ifndef DATASET_H
#define DATASET_H

#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <cstddef>

#include "SolarRecord.h"

using namespace std;

class Dataset
{
public:

    // =========================================
    // 1. GENERATE RANDOM DATE
    // =========================================

    static string generateDate(mt19937& generator)
    {
        uniform_int_distribution<int> yearDist(2024, 2026);
        uniform_int_distribution<int> monthDist(1, 12);

        int year = yearDist(generator);
        int month = monthDist(generator);

        int daysInMonth[] =
        {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        bool leapYear =
            (year % 400 == 0) ||
            (year % 4 == 0 && year % 100 != 0);

        if (leapYear)
            daysInMonth[1] = 29;

        uniform_int_distribution<int> dayDist(
            1, daysInMonth[month - 1]
        );

        int day = dayDist(generator);

        stringstream date;

        date << setw(4) << setfill('0') << year << "-"
             << setw(2) << setfill('0') << month << "-"
             << setw(2) << setfill('0') << day;

        return date.str();
    }

    // =========================================
    // 2. GENERATE ONE CSV DATASET
    // =========================================

    static bool generateCSV(
        const string& filename,
        int numberOfRecords,
        unsigned int seed = 12345
    )
    {
        if (numberOfRecords <= 0)
        {
            cout << "Invalid dataset size!" << endl;
            return false;
        }

        ofstream file(filename.c_str());

        if (!file.is_open())
        {
            cout << "Unable to create file: "
                 << filename << endl;

            return false;
        }

        mt19937 generator(seed);

        uniform_int_distribution<int> panelDist(1, 500);

        uniform_real_distribution<double> energyDist(0.0, 8.0);

        uniform_real_distribution<double> voltageDist(30.0, 45.0);

        uniform_int_distribution<int> statusDist(0, 2);

        string statuses[] =
        {
            "Normal",
            "Warning",
            "Offline"
        };

        // Write CSV header

        file << "recordID,panelID,date,energyKWh,voltage,status\n";

        // Generate records

        for (int i = 0; i < numberOfRecords; i++)
        {
            SolarRecord record;

            record.recordID = 100001 + i;

            record.panelID = panelDist(generator);

            record.date = generateDate(generator);

            record.energyKWh = energyDist(generator);

            record.voltage = voltageDist(generator);

            record.status = statuses[statusDist(generator)];

            // Validate record

            if (!isValidRecord(record))
            {
                cout << "Invalid generated record!" << endl;

                file.close();

                return false;
            }

            // Save record to CSV

            file << record.recordID << ","
                 << record.panelID << ","
                 << record.date << ","
                 << fixed << setprecision(2)
                 << record.energyKWh << ","
                 << record.voltage << ","
                 << record.status << "\n";
        }

        file.close();

        if (!file)
        {
            cout << "Error writing CSV file!" << endl;
            return false;
        }

        cout << "\nDataset Generated Successfully!" << endl;

        cout << "File Name: " << filename << endl;

        cout << "Total Records: "
             << numberOfRecords << endl;

        return true;
    }

    // =========================================
    // 3. GENERATE ALL REQUIRED DATASETS
    // =========================================

    static void generateAllDatasets()
    {
        cout << "\n========== DATASET GENERATION ==========\n";

        bool success = true;

        success = generateCSV(
            "solar_10000.csv", 10000
        ) && success;

        success = generateCSV(
            "solar_25000.csv", 25000
        ) && success;

        success = generateCSV(
            "solar_50000.csv", 50000
        ) && success;

        success = generateCSV(
            "solar_100000.csv", 100000
        ) && success;

        if (success)
        {
            cout << "\nAll Datasets Generated Successfully!"
                 << endl;
        }
        else
        {
            cout << "\nSome datasets could not be generated."
                 << endl;
        }
    }

    // =========================================
    // 4. PARSE ONE CSV RECORD
    // =========================================

    static bool parseRecord(
        const string& line,
        SolarRecord& record
    )
    {
        stringstream ss(line);

        string recordID;
        string panelID;
        string date;
        string energy;
        string voltage;
        string status;
        string extra;

        if (!getline(ss, recordID, ',') ||
            !getline(ss, panelID, ',') ||
            !getline(ss, date, ',') ||
            !getline(ss, energy, ',') ||
            !getline(ss, voltage, ',') ||
            !getline(ss, status))
        {
            return false;
        }

        // Reject extra columns

        if (status.find(',') != string::npos)
            return false;

        try
        {
            size_t p1, p2, p3, p4;

            record.recordID = stoi(recordID, &p1);

            record.panelID = stoi(panelID, &p2);

            record.energyKWh = stod(energy, &p3);

            record.voltage = stod(voltage, &p4);

            if (p1 != recordID.size() ||
                p2 != panelID.size() ||
                p3 != energy.size() ||
                p4 != voltage.size())
            {
                return false;
            }

            record.date = date;

            record.status = status;

            return isValidRecord(record);
        }
        catch (...)
        {
            return false;
        }
    }

    // =========================================
    // 5. LOAD CSV INTO ANY DATA STRUCTURE
    // =========================================

    template <typename Structure>

    static bool loadCSV(
        const string& filename,
        Structure& structure,
        int& loadedRecords,
        int& rejectedRecords
    )
    {
        ifstream file(filename.c_str());

        loadedRecords = 0;
        rejectedRecords = 0;

        if (!file.is_open())
        {
            cout << "Unable to open CSV file!"
                 << endl;

            return false;
        }

        string line;

        // Read CSV header

        if (!getline(file, line))
        {
            cout << "CSV file is empty!" << endl;

            return false;
        }

        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);

        if (line !=
            "recordID,panelID,date,energyKWh,voltage,status")
        {
            cout << "Invalid CSV header!" << endl;

            return false;
        }

        // Read records one by one

        while (getline(file, line))
        {
            if (!line.empty() && line[line.size() - 1] == '\r')
                line.erase(line.size() - 1);

            if (line.empty())
                continue;

            SolarRecord record;

            if (!parseRecord(line, record))
            {
                rejectedRecords++;
                continue;
            }

            if (structure.insert(record))
            {
                loadedRecords++;
            }
            else
            {
                rejectedRecords++;
            }
        }

        if (file.bad())
        {
            cout << "Error reading CSV file!" << endl;
            return false;
        }

        file.close();

        cout << "\n========== CSV LOADING RESULTS ==========\n";

        cout << "File: " << filename << endl;

        cout << "Successfully Loaded: "
             << loadedRecords << endl;

        cout << "Rejected Records: "
             << rejectedRecords << " " << endl;

        return true;
    }

};

#endif