#pragma once
// Singly linked list: tail pointer for appending, linear search O(n)
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

struct ListNode
{
    int roomID, capacity, occupied;
    string block, studentName;
    ListNode *next;
};

class LinkedList
{
private:
    ListNode *head;
    ListNode *tail;
    int count;

public:
    void appendRoom(int id, string block, int seats)
    {
        ListNode *node = new ListNode{id, seats, 0, block, "", NULL};

        if (head == NULL)
            head = tail = node;
        else
        {
            tail->next = node;
            tail = node;
        }
        count++;
    }
    LinkedList()
    {
        head = NULL;
        tail = NULL;
        count = 0;
    }

    ~LinkedList()
    {
        ListNode *current = head;

        while (current != NULL)
        {
            ListNode *temp = current;
            current = current->next;
            delete temp;
        }
    }

    bool insertRoom(int id, string block, int seats)
    {
        return insertRoom(id, block, seats, 0);
    }

    bool insertRoom(int id, string block, int seats, int occupied)
    {
        if (id <= 0 || seats <= 0 ||
            occupied < 0 || occupied > seats ||
            searchRoom(id) != NULL)
            return false;

        ListNode *temp = new ListNode;

        temp->roomID = id;
        temp->block = block;
        temp->capacity = seats;
        temp->occupied = occupied;
        temp->studentName = "";
        temp->next = NULL;

        if (head == NULL)
        {
            head = temp;
            tail = temp;
        }
        else
        {
            tail->next = temp;
            tail = temp;
        }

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

        while (count < maxRooms && getline(file, line))
        {
            stringstream ss(line);

            string idText, block, capacityText, occupiedText;

            getline(ss, idText, ',');
            getline(ss, block, ',');
            getline(ss, capacityText, ',');
            getline(ss, occupiedText, ',');

            int id = stoi(idText);
            int seats = stoi(capacityText);
            int occupied = stoi(occupiedText);

            insertRoom(id, block, seats, occupied);
        }

        file.close();

        cout << count << " rooms loaded successfully.\n";
        return true;
    }

    ListNode *searchRoom(int id)
    {
        ListNode *current = head;

        while (current != NULL)
        {
            if (current->roomID == id)
                return current;

            current = current->next;
        }

        return NULL;
    }

    bool allocateRoom(int id, string student)
    {
        ListNode *room = searchRoom(id);

        if (room == NULL || room->occupied >= room->capacity)
            return false;

        room->occupied++;
        room->studentName = student;

        return true;
    }

    bool cancelAllocation(int id)
    {
        ListNode *room = searchRoom(id);

        if (room == NULL || room->occupied == 0)
            return false;

        room->occupied--;

        if (room->occupied == 0)
            room->studentName = "";

        return true;
    }

    bool updateCapacity(int id, int seats)
    {
        ListNode *room = searchRoom(id);

        if (room == NULL || seats <= 0 ||
            seats < room->occupied)
            return false;

        room->capacity = seats;
        return true;
    }

    bool deleteRoom(int id)
    {
        ListNode *current = head;
        ListNode *previous = NULL;

        while (current != NULL && current->roomID != id)
        {
            previous = current;
            current = current->next;
        }

        if (current == NULL || current->occupied > 0)
            return false;

        if (previous == NULL)
            head = current->next;
        else
            previous->next = current->next;

        if (current == tail)
            tail = previous;

        delete current;
        count--;

        if (head == NULL)
            tail = NULL;

        return true;
    }

    void displayRooms()
    {
        cout << "\nID\tBlock\tCapacity\tOccupied\n";

        ListNode *current = head;

        while (current != NULL)
        {
            cout << current->roomID << "\t"
                 << current->block << "\t"
                 << current->capacity << "\t\t"
                 << current->occupied << endl;

            current = current->next;
        }
    }

    // Used by the benchmark: true if the room exists
    bool contains(int id)
    {
        return searchRoom(id) != NULL;
    }

    // Prints one room for the interactive menu
    bool printRoom(int id)
    {
        ListNode *r = searchRoom(id);
        if (r == NULL)
            return false;
        cout << "Room " << r->roomID << " | " << r->block
             << " | Capacity " << r->capacity
             << " | Occupied " << r->occupied << endl;
        return true;
    }

    // Approximate bytes held by this structure
    size_t memoryBytes()
    {
        return count * sizeof(ListNode);
    }

    int getCount()
    {
        return count;
    }
};
