
#ifndef SOLAR_RECORD_H
#define SOLAR_RECORD_H

#include <iostream>
#include <string>
#include <cmath>

using namespace std;

struct SolarRecord
{
    int recordID;
    int panelID;
    string date;
    double energyKWh;
    double voltage;
    string status;
};

// Check whether the status is valid
bool isValidStatus(string status)
{
    return status == "Normal" ||
           status == "Warning" ||
           status == "Offline";
}

// Check date format and actual calendar date
bool isValidDate(string date)
{
    if (date.length() != 10)
        return false;

    if (date[4] != '-' || date[7] != '-')
        return false;

    for (int i = 0; i < 10; i++)
    {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9'))
            return false;
    }

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    if (year < 1 || month < 1 || month > 12)
        return false;

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    bool leapYear = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

    if (leapYear)
        daysInMonth[1] = 29;

    return day >= 1 && day <= daysInMonth[month - 1];
}

// Validate the complete solar record
bool isValidRecord(const SolarRecord &record)
{
    if (record.recordID <= 0)
        return false;

    if (record.panelID <= 0)
        return false;

    if (!isValidDate(record.date))
        return false;

    if (!isfinite(record.energyKWh) || record.energyKWh < 0)
        return false;

    if (!isfinite(record.voltage) || record.voltage < 0)
        return false;

    if (!isValidStatus(record.status))
        return false;

    return true;
}

// Display one solar record
void displayRecord(const SolarRecord &record)
{
    cout << "Record ID: " << record.recordID << endl;
    cout << "Panel ID: " << record.panelID << endl;
    cout << "Date: " << record.date << endl;
    cout << "Energy: " << record.energyKWh << " kWh" << endl;
    cout << "Voltage: " << record.voltage << endl;
    cout << "Status: " << record.status << endl;
    cout << "-----------------------------" << endl;
}

#endif
