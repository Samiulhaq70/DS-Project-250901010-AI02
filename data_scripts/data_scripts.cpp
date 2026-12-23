#include <iostream>
#include <fstream>
#include <cstdlib>

using namespace std;

int main() {
    int total;

    cout << "Enter number of room records: ";
    cin >> total;

    if (total <= 0) {
        cout << "Invalid number.\n";
        return 1;
    }

    // ".." means go one folder up, then into data
    ofstream file("../data/hostel_rooms.csv");

    if (!file.is_open()) {
        cout << "Cannot create dataset file.\n";
        return 1;
    }

    srand(42); // same data every time

    file << "RoomID,Block,Capacity,Occupied\n";

    for (int i = 1; i <= total; i++) {
        int capacity = 2 + rand() % 4;          // 2 to 5
        int occupied = rand() % (capacity + 1); // 0 to capacity
        char block = 'A' + (i % 4);             // A to D

        file << i << ",Block-" << block << ","
             << capacity << "," << occupied << "\n";
    }

    file.close();
    cout << total << " room records generated successfully.\n";

    return 0;
}