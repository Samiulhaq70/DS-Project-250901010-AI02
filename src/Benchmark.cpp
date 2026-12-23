#pragma once
// Runs the same data and the same operations on all three structures
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <vector>
#include <random>
#include <algorithm>

#include "DynamicArray.cpp"
#include "LinkedList.cpp"
#include "BST.cpp"

using namespace std;
using namespace chrono;

const int OPERATIONS = 10000;

struct Record { int id; string block; int seats, occupied; };
struct Operation { int type, id; };

// std::vector is used only to hold the input data, not as a compared structure
vector<Record> readRecords(string filename) {
    vector<Record> data;
    ifstream file(filename);
    string line, id, block, seats, occupied;
    getline(file, line); // header

    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, id, ',');
        getline(ss, block, ',');
        getline(ss, seats, ',');
        getline(ss, occupied, ',');
        data.push_back({stoi(id), block, stoi(seats), stoi(occupied)});
    }
    return data;
}

// Every structure starts with the same empty rooms
template <class T>
void testStructure(string name, string order, const vector<Record>& data,
                   const vector<Operation>& ops, ofstream& file) {
    T s;
    int n = data.size();

    auto start = high_resolution_clock::now();
    for (const Record& r : data)
        s.appendRoom(r.id, r.block, r.seats);
    auto end = high_resolution_clock::now();
    double insertTime = duration<double, milli>(end - start).count();

    double memory = s.memoryBytes() / (1024.0 * 1024.0);
    long long successful = 0; // stops the compiler removing the work

    start = high_resolution_clock::now();
    for (const Operation& op : ops) {
        switch (op.type) {
        case 0: successful += s.contains(op.id); break;
        case 1: successful += s.allocateRoom(op.id, "Student"); break;
        case 2: successful += s.cancelAllocation(op.id); break;
        case 3: successful += s.updateCapacity(op.id, 5); break;
        case 4: successful += s.deleteRoom(op.id); break;
        default: successful += s.insertRoom(op.id, "Block-A", 4);
        }
    }
    end = high_resolution_clock::now();
    double operationTime = duration<double, milli>(end - start).count();

    file << n << "," << name << "," << order << "," << insertTime << ","
         << operationTime << "," << memory << "," << successful << "\n";
    cout << "  " << name << " (" << order << ")"
     << " | Insert: " << insertTime << " ms"
     << " | Operations: " << operationTime << " ms"
     << " | Memory: " << memory << " MB" << endl;
}

void runAllBenchmarks() {
    vector<Record> all = readRecords("data/hostel_rooms.csv");

    if (all.size() < 100000) {
        cout << "Need 100000 records. Run the dataset generator first.\n";
        return;
    }

    ofstream file("benchmarks/benchmark_results.csv");
    if (!file.is_open()) {
        cout << "Cannot create benchmark file.\n";
        return;
    }

    file << "Dataset Size,Data Structure,Input Order,Insertion Time (ms),"
         << "Mixed Operations Time (ms),Approx Memory (MB),Successful Operations\n";

    int sizes[] = {10000, 25000, 50000, 100000};

    for (int n : sizes) {
        cout << "\nTesting " << n << " records...\n";

        // mt19937 is used because rand() on Windows may stop at 32767
        mt19937 random(42);

        vector<Record> sorted(all.begin(), all.begin() + n);
        vector<Record> shuffled = sorted;
        shuffle(shuffled.begin(), shuffled.end(), random);

        // types: search, allocate, cancel, update, delete, insert
        vector<Operation> ops;
        int nextID = n + 1;
        for (int i = 0; i < OPERATIONS; i++) {
            int type = random() % 6;
            int id = (type == 5) ? nextID++ : 1 + random() % n;
            ops.push_back({type, id});
        }

        for (int pass = 0; pass < 2; pass++) {
            const vector<Record>& data = pass == 0 ? shuffled : sorted;
            string order = pass == 0 ? "Shuffled" : "Sorted";

            testStructure<DynamicArray>("Dynamic Array", order, data, ops, file);
            testStructure<LinkedList>("Singly Linked List", order, data, ops, file);
            testStructure<BST>("Binary Search Tree", order, data, ops, file);
        }
    }

    cout << "\nResults saved in benchmarks/benchmark_results.csv\n";
}