// A hospital maintains emergency patient records using numeric patient identification numbers.
// Since emergency registrations arrive continuously, the hospital requires a system that can locate records
// efficiently even when multiple patient IDs generate the same initial hash index.
// The hospital uses double hashing because the second hash function helps determine the distance between
// alternative storage positions.
// The following patient IDs are received:
// 18, 31, 44, 57, 70, 83, 96, 109

// Develop a C++ program using a hash table of size 13 and implement double hashing with the following
// functions:
// h_1(k)=k mod 13
// h_2(k)=7-(k mod 7)
// h(k,i)=(h_1(k) +i* h_2(k)) mod 13

// The hospital requires the following operations:
// 1. Insert all patient IDs in the specified order.
// 2. Search for patient IDs 83 and 120.
// 3. Remove patient ID 44 from the system.
// 4. Register patient ID 135.
// 5. Search for patient ID 135 and patient ID 44.
// 6. Register patient ID 148.
// 7. Attempt to register patient ID 83 again.
// 8. Remove patient ID 57.
// 9. Display the final hash table and the total number of collisions.

// Special conditions:
//  Deletion must not break the probing sequence of other patients.
//  The system must reuse deleted positions when appropriate.
//  Duplicate patient IDs must not be stored.
//  The probing process must terminate correctly if no available position can be found.
//  The collision count must represent occupied positions encountered during insertion, not the number of
// times a hash function is calculated.

#include <iostream>
using namespace std;

const int SIZE = 13;

const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

int table[SIZE];
int status[SIZE];

int collisions = 0;

// first hash function
int h1(int key)
{
    return key % SIZE;
}

// second hash function
int h2(int key)
{
    return 7 - (key % 7);
}

// Double hashing formula
int hashFunction(int key, int i)
{
    return (h1(key) + i * h2(key)) % SIZE;
}

// insert transaction
void insert(int key)
{
    int firstDeleted = -1;
    int localCollisions = 0;

    for (int i = 0; i < SIZE; i++)
    {
        int index = hashFunction(key, i);

        if (status[index] == OCCUPIED)
        {
            // prevent duplicate insertion
            if (table[index] == key)
            {
                cout << key << " already exists." << endl;
                return;
            }

            localCollisions++;
        }

        else if (status[index] == DELETED)
        {
            // remember first deleted position
            if (firstDeleted == -1)
            {
                firstDeleted = index;
            }
        }

        else if (status[index] == EMPTY)
        {
            // reuse deleted position if available
            int position;

            if (firstDeleted != -1)
            {
                position = firstDeleted;
            }
            else
            {
                position = index;
            }

            table[position] = key;
            status[position] = OCCUPIED;

            collisions += localCollisions;
            cout << key << " inserted at " << position << endl;
            return;
        }
    }

    // No EMPTY position found, but a deleted position can still be reused
    if (firstDeleted != -1)
    {
        table[firstDeleted] = key;
        status[firstDeleted] = OCCUPIED;

        collisions += localCollisions;

        cout << key << " inserted at " << firstDeleted << endl;
    }
    else
    {
        cout << "Hash table is full" << endl;
    }
}

bool search(int key)
{
    for (int i = 0; i < SIZE; i++)
    {
        int index = hashFunction(key, i);

        if (status[index] == EMPTY)
        {
            cout << key << " not found\n";
            return false;
        }

        if (status[index] == OCCUPIED && table[index] == key)
        {
            cout << key << " found at index " << index << endl;
            return true;
        }
    }

    cout << key << " not found\n";
    return false;
}

void removeKey(int key)
{
    for (int i = 0; i < SIZE; i++)
    {
        int index = hashFunction(key, i);

        if (status[index] == EMPTY)
        {
            cout << key << " not found\n";
            return;
        }

        if (status[index] == OCCUPIED && table[index] == key)
        {
            status[index] = DELETED;
            cout << key << " deleted\n";
            return;
        }
    }
    cout << key << " not found\n";
}

void display()
{
    cout << "\nFinal Hash Table:\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << i << " -> ";

        if (status[i] == EMPTY)
        {
            cout << "EMPTY";
        }
        else if (status[i] == DELETED)
        {
            cout << "DELETED";
        }
        else
        {
            cout << table[i] << " (OCCUPIED)";
        }

        cout << endl;
    }

    cout << "\nTotal Collisions: " << collisions << endl;
}

int main()
{
    // Initialize hash table
    for (int i = 0; i < SIZE; i++)
    {
        status[i] = EMPTY;
    }

    // 1. Insert all IDs
    insert(18);
    insert(31);
    insert(44);
    insert(57);
    insert(70);
    insert(83);
    insert(96);
    insert(109);

    // 2. Search
    search(83);
    search(120);

    // 3. Delete 44
    removeKey(44);

    // 4. Insert 135
    insert(135);

    // 5. Search
    search(135);
    search(44);

    // 6. Insert 148
    insert(148);

    // 7. Attempt duplicate
    insert(83);

    // 8. Delete 57
    removeKey(57);

    // 9. Display
    display();

    return 0;
}