#pragma once
// Dynamic array: unsorted, linear search O(n), capacity doubles when full
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

struct Room
{
    int roomID, capacity, occupied;
    string block, studentName;
};

class DynamicArray
{
private:
    Room *rooms;
    int capacity, count;

    void resize()
    {
        capacity *= 2;
        Room *temp = new Room[capacity];

        for (int i = 0; i < count; i++)
            temp[i] = rooms[i];

        delete[] rooms;
        rooms = temp;
    }

public:
    void appendRoom(int id, string block, int seats)
    {
        if (count == capacity)
            resize();
        rooms[count++] = {id, seats, 0, block, ""};
    }
    DynamicArray()
    {
        capacity = 10;
        count = 0;
        rooms = new Room[capacity];
    }

    ~DynamicArray()
    {
        delete[] rooms;
    }

    bool insertRoom(int id, string block, int seats)
    {
        if (searchRoom(id) != -1 || id <= 0 || seats <= 0)
            return false;

        if (count == capacity)
            resize();

        rooms[count] = {id, seats, 0, block, ""};
        count++;

        return true;
    }

    bool loadFromCSV(string filename, int maxRooms)
    {
        ifstream file(filename);

        if (!file.is_open())
        {
            cout << "Cannot open dataset file.\n";
            return false;
        }

        string line;
        getline(file, line);

        count = 0;

        while (count < maxRooms && getline(file, line))
        {
            stringstream ss(line);

            string id, block, seats, occupied;

            getline(ss, id, ',');
            getline(ss, block, ',');
            getline(ss, seats, ',');
            getline(ss, occupied, ',');

            int roomID = stoi(id);
            int capacity = stoi(seats);
            int used = stoi(occupied);

            if (roomID <= 0 || capacity <= 0 ||
                used < 0 || used > capacity)
                continue;

            if (count == this->capacity)
                resize();

            rooms[count] = {roomID, capacity, used, block, ""};
            count++;
        }

        file.close();

        cout << count << " rooms loaded successfully.\n";
        return true;
    }

    int searchRoom(int id)
    {
        for (int i = 0; i < count; i++)
            if (rooms[i].roomID == id)
                return i;

        return -1;
    }

    bool allocateRoom(int id, string student)
    {
        int i = searchRoom(id);

        if (i == -1 || rooms[i].occupied >= rooms[i].capacity)
            return false;

        rooms[i].occupied++;
        rooms[i].studentName = student;

        return true;
    }

    bool cancelAllocation(int id)
    {
        int i = searchRoom(id);

        if (i == -1 || rooms[i].occupied == 0)
            return false;

        rooms[i].occupied--;

        if (rooms[i].occupied == 0)
            rooms[i].studentName = "";

        return true;
    }

    bool updateCapacity(int id, int seats)
    {
        int i = searchRoom(id);

        if (i == -1 || seats <= 0 || seats < rooms[i].occupied)
            return false;

        rooms[i].capacity = seats;
        return true;
    }

    bool deleteRoom(int id)
    {
        int i = searchRoom(id);

        if (i == -1 || rooms[i].occupied > 0)
            return false;

        for (int j = i; j < count - 1; j++)
            rooms[j] = rooms[j + 1];

        count--;
        return true;
    }

    void displayRooms()
    {
        cout << "\nID\tBlock\tCapacity\tOccupied\n";

        for (int i = 0; i < count; i++)
            cout << rooms[i].roomID << "\t"
                 << rooms[i].block << "\t"
                 << rooms[i].capacity << "\t\t"
                 << rooms[i].occupied << endl;
    }

    // Used by the benchmark: true if the room exists
    bool contains(int id)
    {
        return searchRoom(id) != -1;
    }

    // Prints one room for the interactive menu
    bool printRoom(int id)
    {
        int i = searchRoom(id);
        if (i == -1)
            return false;
        cout << "Room " << rooms[i].roomID << " | " << rooms[i].block
             << " | Capacity " << rooms[i].capacity
             << " | Occupied " << rooms[i].occupied << endl;
        return true;
    }

    // Approximate bytes held by this structure
    size_t memoryBytes()
    {
        return capacity * sizeof(Room);
    }

    int getCount()
    {
        return count;
    }
};
