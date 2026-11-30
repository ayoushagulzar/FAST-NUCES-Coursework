// A university maintains admission records using students&#39; application numbers. Due to limited
// storage, multiple applications may be assigned to the same location in the university's record system.
// The university has decided to use separate chaining to manage these records.
// Each application record contains an application number and the student's name. The following
// applications are received in the given order:

// Application No. Student Name
//     27              Ali
//     37              Sara
//     17              Ahmed
//     42              Hina
//     52              Zain
//     62              Ayesha
//     34              Usman
//     44              Fatima
//     54              Hamza
//     24              Maryam

// The university also receives requests to modify its admission records. However, some requests may
// involve applications that have already been removed or records that are stored in the same chain.

// Develop a C++ application using a hash table of size 10 and separate chaining. Use the division method
// for calculating the initial index.
// The system must perform the following operations:
// 1. Insert all the given application records into the hash table in the specified order.
// 2. Search for application numbers 62 and 72. Display the complete student information whenever a
// record is found.
// 3. Remove application number 27 from the admission system.
// 4. Remove application number 54.
// 5. Register a new application with number 47 and student name &quot;Daniyal&quot;.
// 6. Before inserting a new application, ensure that the same application number does not already exist
// in the system.
// 7. Search for application numbers 37, 54 and 47 after all modifications.
// 8. Display the complete hash table, including empty indexes and their linked-list contents.

// Special condition: Your deletion operation must correctly handle removal of the first node, a node
// from the middle and a node from the end of a linked list. You are not allowed to rebuild the entire
// linked list after deletion.

#include <iostream>
using namespace std;

const int SIZE = 10;

struct Node
{
    int appNo;
    string name;
    Node *next;
};

Node *table[SIZE] = {NULL};

// calculate index
int hashFunction(int key)
{
    return key % SIZE;
}

// insert a new application
void insert(int appNo, string name)
{
    int index = hashFunction(appNo);

    // check duplicate
    Node *temp = table[index];

    while (temp != NULL)
    {
        if (temp->appNo == appNo)
        {
            cout << "Duplicate application number!\n";
            return;
        }

        temp = temp->next;
    }

    // create new node
    Node *newNode = new Node;
    newNode->appNo = appNo;
    newNode->name = name;
    newNode->next = NULL;

    // if chain is empty
    if (table[index] == NULL)
    {
        table[index] = newNode;
    }
    else
    {
        // go to last node
        temp = table[index];
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
    }
}

// search an application
void search(int appNo)
{
    int index = hashFunction(appNo);
    Node *temp = table[index];

    while (temp != NULL)
    {
        if (temp->appNo == appNo)
        {
            cout << "Found: " << temp->appNo << " - " << temp->name << endl;
            return;
        }

        temp = temp->next;
    }

    cout << appNo << " not found\n";
}

// delte an application
void removeRecord(int appNo)
{
    int index = hashFunction(appNo);
    Node *current = table[index];
    Node *prev = NULL;

    while (current != NULL)
    {
        if (current->appNo == appNo)
        {
            // delete first node
            if (prev == NULL)
            {
                table[index] = current->next;
            }
            else
            {
                // delete middle or last node
                prev->next = current->next;
            }
            delete current;
            cout << appNo << " deleted." << endl;
            return;
        }
        prev = current;
        current = current->next;
    }
    cout << appNo << " not found\n";
}

// display entire hash table
void display()
{
    for (int i = 0; i < SIZE; i++)
    {
        cout << i << " -> ";

        Node *temp = table[i];

        while (temp != NULL)
        {
            cout << "(" << temp->appNo << " , " << temp->name << ") -> ";
            temp = temp->next;
        }

        cout << "NULL" << endl;
    }
}

int main()
{
    insert(27, "Ali");
    insert(37, "Sara");
    insert(17, "Ahmed");
    insert(42, "Hina");
    insert(52, "Zain");
    insert(62, "Ayesha");
    insert(34, "Usman");
    insert(44, "Fatima");
    insert(54, "Hamza");
    insert(24, "Maryam");

    search(62);
    search(72);

    removeRecord(27);
    removeRecord(54);

    insert(47, "Daniyal");

    search(37);
    search(54);
    search(47);

    cout << "\nFinal Hash Table:\n";
    display();

    return 0;
}