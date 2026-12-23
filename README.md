# Hostel Room Vacancy & Allocation Management Engine

A C++ Data Structures semester project that manages hostel room records using three different data structures and compares their performance in terms of execution time and estimated memory usage.

## Project Overview

This project provides basic hostel room management operations, including searching, allocating, cancelling, updating, inserting, and deleting room records. It also benchmarks three data structures to analyze their efficiency with different dataset sizes.

## Data Structures Implemented

| Data Structure | Description |
|---|---|
| Dynamic Array | Unsorted array with linear search and automatic resizing. |
| Singly Linked List | Linked nodes with a tail pointer for appending. |
| Binary Search Tree (BST) | Organizes records based on Room ID. |

## Dataset

- **Total Records:** 100,000
- **Random Seed:** 42
- **Format:** CSV
- **Columns:** RoomID, Block, Capacity, Occupied

## Technologies & Requirements

- C++
- g++ (MinGW)
- Windows
- Python with Matplotlib

Install Matplotlib:

```bash
python -m pip install matplotlib
```

## Build and Run

1. Open the project folder in Visual Studio Code.
2. Open `src/main.cpp`.
3. Compile and run the project using your C++ compiler or VS Code Run configuration.
4. Use the application menu to perform hostel room management operations.

**Note:** Python and Matplotlib are required only for generating benchmark graphs.

## Benchmark Methodology

- Dataset sizes: 10,000, 25,000, 50,000 and 100,000 records.
- Tests insertion in shuffled and sorted order.
- Performs 10,000 mixed operations: search, allocate, cancel, update, delete, and insert.
- Uses identical records and operations for all three data structures.
- Memory usage is estimated from array and node sizes, not measured peak RAM.

## Time Complexity

| Operation | Array | Linked List | BST Average | BST Worst |
|---|---|---|---|---|
| Search | O(n) | O(n) | O(log n) | O(n) |
| Insert | O(n) | O(n) | O(log n) | O(n) |
| Delete | O(n) | O(n) | O(log n) | O(n) |

## Limitations

- BST can become unbalanced with sorted insertion.
- Menu changes are not saved back to the CSV file.
- Only the latest student name is maintained for each room.

## Project Structure

```text
Hostel-Room-Management/
│
├── src/
├── data_scripts/
├── data/
├── benchmarks/
├── report/
└── README.md
```

## Academic Information

- **Course:** Data Structures and Algorithms
- **Language:** C++
- **Project Type:** Semester Project