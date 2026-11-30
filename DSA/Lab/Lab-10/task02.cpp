// A digital banking system maintains transaction authentication codes in a fixed-size hash table.
// Each transaction receives a unique numeric authentication code. Whenever a new transaction is registered,
// the system calculates its initial storage location.
// Due to repeated collisions, the banking system uses quadratic probing. However, transaction codes may
// expire or become invalid, and their storage locations must be made available for future transactions
// without affecting the authentication of other existing transactions.
// The following transaction codes are received in the given order:
// 22, 33, 44, 55, 66, 77
// Develop a C++ program using a hash table of size 11. Use the division method and the following
// quadratic probing formula:
// h(k,i)=(k mod 11+i^2) mod 11

// The banking system must perform these operations in the specified order:
// 1. Insert all six transaction codes into the hash table.
// 2. Search for transaction codes 55 and 77.
// 3. Mark transaction code 33 as expired and remove it from the active transaction records.
// 4. Search for transaction code 66 again.
// 5. Register a new transaction with code 88.
// 6. Attempt to register transaction code 55 again.
// 7. Remove transaction code 44.
// 8. Register transaction code 99.
// 9. Display the final hash table with the status of every position.

// Special conditions:
//  A deleted position must not immediately terminate a search.
//  A new transaction must reuse an available deleted position where appropriate.
//  Before reusing a deleted position, the system must ensure that the same transaction code does not
// already exist later in its probing sequence.
//  The program must detect unsuccessful searches and prevent duplicate insertion.
// The program must use an appropriate status representation to distinguish between never-used, occupied
// and deleted positions.

#include <iostream>
using namespace std;

const int SIZE = 11;

const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

int table[SIZE];
int status[SIZE];

// calculate quadratic problem index
int hashFunction(int key, int i)
{
    return (key % SIZE + i * i) % SIZE;
}

// insert transaction
void insert(int key)
{
    int firstDeleted = -1;
    int firstEmpty = -1;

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
            firstEmpty = index;
            break;
        }
    }

    // prefer deleted position
    if (firstDeleted != -1)
    {
        table[firstDeleted] = key;
        status[firstDeleted] = OCCUPIED;

        cout << key << " inserted at " << firstDeleted << endl;
    }

    else if (firstEmpty != -1)
    {
        table[firstEmpty] = key;
        status[firstEmpty] = OCCUPIED;

        cout << key << " inserted at " << firstEmpty << endl;
    }

    else
    {
        cout << "No available position for " << key << endl;
    }
}

// search transaction
bool search(int key)
{
    for (int i = 0; i < SIZE; i++)
    {
        int index = hashFunction(key, i);

        if (status[index] == EMPTY)
        {
            return false;
        }

        if (status[index] == OCCUPIED && table[index] == key)
        {
            cout << key << " found at index " << index << endl;
            return true;
        }
    }

    return false;
}

// delete transaction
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
}

int main()
{
    // Initialize table
    for (int i = 0; i < SIZE; i++)
    {
        status[i] = EMPTY;
    }

    // 1. Insert all transaction codes
    insert(22);
    insert(33);
    insert(44);
    insert(55);
    insert(66);
    insert(77);

    // 2. Search
    search(55);
    search(77);

    // 3. Delete 33
    removeKey(33);

    // 4. Search 66 again
    search(66);

    // 5. Insert 88
    insert(88);

    // 6. Attempt duplicate insertion
    insert(55);

    // 7. Delete 44
    removeKey(44);

    // 8. Insert 99
    insert(99);

    // 9. Display
    display();

    return 0;
}
