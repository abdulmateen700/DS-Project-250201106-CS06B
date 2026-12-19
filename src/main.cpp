
#include "SolarRecord.h"

int main()
{
    SolarRecord record;

    record.recordID = 100001;
    record.panelID = 24;
    record.date = "2026-11-03";
    record.energyKWh = 4.75;
    record.voltage = 38.2;
    record.status = "Normal";

    if (isValidRecord(record))
    {
        cout << "Record is valid!" << endl;
        displayRecord(record);
    }
    else
    {
        cout << "Invalid record!" << endl;
    }

    return 0;
}
