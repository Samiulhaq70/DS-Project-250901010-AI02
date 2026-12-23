#pragma once
// Binary search tree (not balanced): O(log n) average, O(n) worst case
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

struct TreeNode
{
    int roomID, capacity, occupied;
    string block, studentName;
    TreeNode *left;
    TreeNode *right;
};

class BST
{
private:
    TreeNode *root;
    int count;

    // No recursion here: sorted input makes a very deep tree,
    // and deep recursion can overflow the stack.
    void destroyTree()
    {
        while (root != NULL)
        {
            if (root->left != NULL)
            { // rotate right
                TreeNode *child = root->left;
                root->left = child->right;
                child->right = root;
                root = child;
            }
            else
            {
                TreeNode *next = root->right;
                delete root;
                root = next;
            }
        }
    }

public:
    void appendRoom(int id, string block, int seats)
    {
        insertRoom(id, block, seats); // a tree must still find the position
    }
    BST()
    {
        root = NULL;
        count = 0;
    }

    ~BST()
    {
        destroyTree();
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

        TreeNode *temp = new TreeNode;

        temp->roomID = id;
        temp->block = block;
        temp->capacity = seats;
        temp->occupied = occupied;
        temp->studentName = "";
        temp->left = NULL;
        temp->right = NULL;

        if (root == NULL)
        {
            root = temp;
        }
        else
        {
            TreeNode *current = root;

            while (true)
            {
                if (id < current->roomID)
                {
                    if (current->left == NULL)
                    {
                        current->left = temp;
                        break;
                    }
                    current = current->left;
                }
                else
                {
                    if (current->right == NULL)
                    {
                        current->right = temp;
                        break;
                    }
                    current = current->right;
                }
            }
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

    TreeNode *searchRoom(int id)
    {
        TreeNode *current = root;

        while (current != NULL)
        {
            if (current->roomID == id)
                return current;

            if (id < current->roomID)
                current = current->left;
            else
                current = current->right;
        }

        return NULL;
    }

    bool allocateRoom(int id, string student)
    {
        TreeNode *room = searchRoom(id);

        if (room == NULL || room->occupied >= room->capacity)
            return false;

        room->occupied++;
        room->studentName = student;

        return true;
    }

    bool cancelAllocation(int id)
    {
        TreeNode *room = searchRoom(id);

        if (room == NULL || room->occupied == 0)
            return false;

        room->occupied--;

        if (room->occupied == 0)
            room->studentName = "";

        return true;
    }

    bool updateCapacity(int id, int seats)
    {
        TreeNode *room = searchRoom(id);

        if (room == NULL || seats <= 0 ||
            seats < room->occupied)
            return false;

        room->capacity = seats;
        return true;
    }

    bool deleteRoom(int id)
    {
        // link = the pointer that points to the current node
        TreeNode **link = &root;

        while (*link != NULL && (*link)->roomID != id)
            link = id < (*link)->roomID ? &(*link)->left : &(*link)->right;

        TreeNode *node = *link;

        if (node == NULL || node->occupied > 0)
            return false;

        // Two children: copy the in-order successor here, then remove it
        if (node->left != NULL && node->right != NULL)
        {
            link = &node->right;

            while ((*link)->left != NULL)
                link = &(*link)->left;

            TreeNode *successor = *link;
            node->roomID = successor->roomID;
            node->block = successor->block;
            node->capacity = successor->capacity;
            node->occupied = successor->occupied;
            node->studentName = successor->studentName;
            node = successor;
        }

        *link = node->left != NULL ? node->left : node->right;
        delete node;
        count--;
        return true;
    }

    // In-order traversal using our own stack (sorted by Room ID)
    void displayRooms()
    {
        cout << "\nID\tBlock\tCapacity\tOccupied\n";

        TreeNode **stack = new TreeNode *[count + 1];
        int top = 0;
        TreeNode *node = root;

        while (node != NULL || top > 0)
        {
            while (node != NULL)
            {
                stack[top++] = node;
                node = node->left;
            }

            node = stack[--top];
            cout << node->roomID << "\t" << node->block << "\t"
                 << node->capacity << "\t\t" << node->occupied << endl;
            node = node->right;
        }

        delete[] stack;
    }

    // Used by the benchmark: true if the room exists
    bool contains(int id)
    {
        return searchRoom(id) != NULL;
    }

    // Prints one room for the interactive menu
    bool printRoom(int id)
    {
        TreeNode *r = searchRoom(id);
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
        return count * sizeof(TreeNode);
    }

    int getCount()
    {
        return count;
    }
};
