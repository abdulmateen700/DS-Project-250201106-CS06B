# DS-Project-250201106-CS06B
Data Structures Architecture semester Project. 

Abdul Mateen
250201106
CS-06-B

# SolarLog

## About the Project
SolarLog is a C++ console program for storing and managing solar panel records.

Each record contains:
- Record ID
- Panel ID
- Date
- Energy generated (kWh)
- Voltage
- Status

## Data Structures
The project compares three data structures:
1. Dynamic Array
2. Singly Linked List
3. Binary Search Tree

## Main Features
- Generate CSV datasets
- Insert records
- Search records by ID
- Update records
- Delete records
- Display records
- Run correctness tests
- Run benchmark tests
- Run stress tests

## Dataset Sizes
The benchmark is configured for:
- 10,000 records
- 25,000 records
- 50,000 records
- 100,000 records

The benchmark repeats each test five times for each data structure.

## How to Compile
Open a terminal in the folder containing `main.cpp` and run:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o SolarLog.exe
```

## How to Run
On Windows PowerShell, run:

```powershell
.\SolarLog.exe
```

Use the menu:
1. Generate Datasets
2. Run Correctness Tests
3. Run Benchmark
4. Run Stress Testing
5. Run Complete Testing
0. Exit

## Benchmark Output
The benchmark writes its results to:

`benchmark_results.csv`


## Project Files
The project includes C++ header files, `main.cpp`, CSV datasets and test/benchmark files
