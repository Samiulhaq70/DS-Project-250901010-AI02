#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <direct.h> // for _chdir (Windows)

#include "DynamicArray.cpp"
#include "LinkedList.cpp"
#include "BST.cpp"
#include "Benchmark.cpp"

using namespace std;

// Reads a whole line and repeats until it is a number
int readInt(string prompt)
{
    string line, extra;
    int value;

    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            exit(0);

        stringstream ss(line);
        if (ss >> value && !(ss >> extra))
            return value;

        cout << "Please enter a whole number.\n";
    }
}

// One menu that works with any of the three structures
template <class T>
void roomManagement()
{
    T rooms;

    cout << "Loading dataset, please wait...\n";
    int maxRooms = readInt("How many rooms to load: ");

    if (!rooms.loadFromCSV("data/hostel_rooms.csv", maxRooms))
        return;

    int choice;
    do
    {
        cout << "\n===== HOSTEL ROOM MANAGEMENT =====\n"
             << "1. Display Rooms\n2. Search Room\n3. Allocate Room\n"
             << "4. Cancel Allocation\n5. Update Capacity\n"
             << "6. Delete Room\n7. Add Room\n0. Back\n";
        choice = readInt("Enter choice: ");

        if (choice == 0)
            break;

        if (choice == 1)
        {
            rooms.displayRooms();
            continue;
        }

        if (choice < 0 || choice > 7)
        {
            cout << "Invalid choice.\n";
            continue;
        }

        int id = readInt("Enter Room ID: ");
        bool ok = false;

        if (choice == 2)
        {
            ok = rooms.printRoom(id);
        }
        else if (choice == 3)
        {
            string name;
            cout << "Enter Student Name: ";
            getline(cin, name);
            ok = !name.empty() && rooms.allocateRoom(id, name);
        }
        else if (choice == 4)
        {
            ok = rooms.cancelAllocation(id);
        }
        else if (choice == 5)
        {
            ok = rooms.updateCapacity(id, readInt("Enter New Capacity: "));
        }
        else if (choice == 6)
        {
            ok = rooms.deleteRoom(id);
        }
        else
        {
            string block;
            cout << "Enter Block (e.g. Block-A): ";
            getline(cin, block);
            int seats = readInt("Enter Capacity: ");
            ok = rooms.insertRoom(id, block, seats);
        }

        cout << (ok ? "Operation successful.\n" : "Operation failed.\n");
    } while (true);
}

int main()
{
    int choice;

    // If started from inside src, move up to the project folder
    ifstream check("data/hostel_rooms.csv");
    if (!check.is_open())
        _chdir("..");

    do
    {
        cout << "\n================================\n"
             << " HOSTEL ROOM MANAGEMENT ENGINE\n"
             << "================================\n"
             << "1. Room Management\n2. Run Benchmarks\n0. Exit\n";
        choice = readInt("Enter choice: ");

        if (choice == 1)
        {
            int type = readInt("Structure: 1. Array  2. Linked List  3. BST : ");
            if (type == 1)
                roomManagement<DynamicArray>();
            else if (type == 2)
                roomManagement<LinkedList>();
            else if (type == 3)
                roomManagement<BST>();
            else
                cout << "Invalid choice.\n";
        }
        else if (choice == 2)
        {
            runAllBenchmarks();
            system("python benchmarks/plot_results.py");
        }
        else if (choice != 0)
            cout << "Invalid choice.\n";
    } while (choice != 0);

    return 0;
}
