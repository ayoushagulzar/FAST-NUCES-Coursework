/*
FAST-NUCES is managing its course enrollments through an online system. Each course has a
unique course code, and the students enrolled in each course are maintained under that code. As
the number of courses increases, efficiently storing and retrieving course information becomes
increasingly important. Sarah, the university's database administrator, decides to implement a
Hash Table using Separate Chaining to manage course enrollments efficiently.

The following courses and their enrolled students are provided:

S.No Course Code  Enrolled Students
1      CS1001        Ali, Maria
2      CS102         Hassan
3      CS103         Basheer, Kamran
4      CS104         Abdullah, Ayesha, Sana
5      CS105         Fatima, Saleem, Saif, Aftab
6      CS502         Talha, Khalid

Requirements:
1. Hash Table Implementation:
     Implement a hash table using a dynamically allocated array of size 7.
     Each index of the hash table should maintain a linked list to handle collisions using
    the Separate Chaining technique.
     Each linked list node should store the course code, the names of enrolled students, the
    total number of enrolled students, and a pointer to the next node.

2. Hash Function:
     Calculate the hash key for each course code by summing all the digits present in the
    course code:
    For example: CS101: (1+0+1=2)
    Use the hash function to determine the initial index: [h(key)=key % tableSize]

3. Sorting Before Insertion:
    Before inserting the courses into the hash table, sort them in ascending order based on the
    total number of students enrolled in each course.
     Use Quick Sort only for sorting.
     Courses having the same number of enrolled students may appear in any order.

4. Dynamic Resizing:
    The hash table must support dynamic resizing.
     After every insertion, calculate the load factor.
     If the load factor exceeds 0.7, resize the hash table to the next prime number greater
    than twice its current size and rehash all existing courses into the newly created hash
    table.

5. Operation to Implement:

     insert(courseCode, studentsNames, studentCount): Inserts a course and its
    enrolled students into the hash table.
     display(): Displays all occupied and empty indices of the hash table, including
    the course codes, enrolled student names, and number of nodes at each index.

6. Final Display:
    Display the following information:
     Each index of the hash table.
     Course codes stored at each index.
     Names of students enrolled in each course.
     Total number of nodes at each index.
     Current hash table size.
     Total number of courses stored.
     Current load factor.

Write a complete C++ program to implement the above course enrollment management system.
Your solution must use Separate Chaining for collision resolution, Quick Sort for sorting, and
dynamic resizing for hash table expansion.
*/

#include <iostream>
#include <string>
using namespace std;

class Node
{
public:
    string courseCode;
    string *students;
    int studentCount;
    Node *next;
};

Node **table;

int tableSize = 7; // initial table size
int countCourses = 0;
const float threshold = 0.7;

// initialize hash table
void initialize()
{
    table = new Node *[tableSize];

    for (int i = 0; i < tableSize; i++)
    {
        table[i] = NULL;
    }
}

int hashFunction(string courseCode)
{
    int sum = 0;

    // we are finding sum of all digits in course code
    for (int i = 0; i < courseCode.length(); i++)
    {
        // if a character is a digit, add it to sum
        if (courseCode[i] >= '0' && courseCode[i] <= '9')
        {
            sum += courseCode[i] - '0'; // here digit are also chars so subtracting '0' is converting digit char in its integer value
        }
    }

    return sum % tableSize;
}

// we check whether a number is prime
bool isPrime(int num)
{
    if (num < 2)
    {
        return false;
    }

    for (int i = 2; i * i <= num; i++)
    {
        if (num % i == 0)
        {
            return false;
        }
    }

    return true;
}

// we find the next prime greater than twice the current size
int getNextPrime()
{
    int num = 2 * tableSize + 1;

    while (!isPrime(num))
    {
        num++; // move to next number until we find a prime number
    }

    return num;
}

// insert course without checking load factor
void insertWithoutRehash(string courseCode, string students[], int studentCount)
{
    int index = hashFunction(courseCode);

    Node *newNode = new Node;

    newNode->courseCode = courseCode;
    newNode->studentCount = studentCount;

    newNode->students = new string[studentCount];

    for (int i = 0; i < studentCount; i++)
    {
        newNode->students[i] = students[i];
    }

    // insert at head of linked list
    newNode->next = table[index];
    table[index] = newNode;

    countCourses++;
}

void rehash()
{
    Node **oldTable = table;
    int oldSize = tableSize;

    tableSize = getNextPrime();

    table = new Node *[tableSize];

    for (int i = 0; i < tableSize; i++)
    {
        table[i] = NULL;
    }

    countCourses = 0;

    // traverse old table and reinsert courses
    for (int i = 0; i < oldSize; i++)
    {
        Node *temp = oldTable[i];

        while (temp != NULL)
        {
            Node *nextNode = temp->next;

            insertWithoutRehash(
                temp->courseCode,
                temp->students,
                temp->studentCount);

            delete[] temp->students;
            delete temp;

            temp = nextNode;
        }
    }

    delete[] oldTable;
}

void insert(string courseCode, string students[], int studentCount)
{
    insertWithoutRehash(courseCode, students, studentCount);

    cout << courseCode << " inserted successfully!" << endl;

    // calculate load factor after insertion
    if ((double)countCourses / tableSize > threshold)
    {
        cout << "Rehashing triggered!" << endl;
        rehash();
    }
}

//================ Sorting before insertion using quick sort ===================
// partition function for quick sort
int partition(Node *courses[], int start, int end)
{
    int pivot = courses[end]->studentCount;
    int i = start - 1;

    for (int j = start; j < end; j++)
    {
        if (courses[j]->studentCount <= pivot)
        {
            i++;
            Node *temp = courses[i];
            courses[i] = courses[j];
            courses[j] = temp;
        }
    }

    i++;

    // place pivot at its correct position
    Node *temp = courses[i];
    courses[i] = courses[end];
    courses[end] = temp;

    return i;
}

// Quick sort
void sort(Node *courses[], int start, int end)
{
    if (start < end)
    {
        int pivotIndex = partition(courses, start, end);
        // left half call
        sort(courses, start, pivotIndex - 1);
        // right half call
        sort(courses, pivotIndex + 1, end);
    }
}

void display()
{
    cout << "\n========== HASH TABLE ==========\n";

    for (int i = 0; i < tableSize; i++)
    {
        cout << "\nIndex " << i << " : ";

        Node *temp = table[i];

        int nodes = 0;

        if (temp == NULL)
        {
            cout << "EMPTY";
        }

        while (temp != NULL)
        {
            cout << "\n  Course Code: " << temp->courseCode;

            cout << "\n  Students: ";

            for (int j = 0; j < temp->studentCount; j++)
            {
                cout << temp->students[j];

                if (j < temp->studentCount - 1)
                    cout << ", ";
            }

            cout << "\n  Student Count: " << temp->studentCount;

            nodes++;

            temp = temp->next;
        }

        cout << "\n  Total Nodes: " << nodes << endl;
    }

    cout << "\n================================";
    cout << "\nCurrent Table Size: " << tableSize;
    cout << "\nTotal Courses: " << countCourses;

    cout << "\nLoad Factor: " << (double)countCourses / tableSize;

    cout << "\n================================\n";
}

// release all allocated memory
void clearTable()
{
    for (int i = 0; i < tableSize; i++)
    {
        Node *temp = table[i];

        while (temp != NULL)
        {
            Node *nextNode = temp->next;

            delete[] temp->students;
            delete temp;

            temp = nextNode;
        }
    }

    delete[] table;
}

int main()
{
    initialize();

    // we create course nodes for sorting
    const int N = 6;

    Node *courses[N];

    string s1[] = {"Ali", "Maria"};
    string s2[] = {"Hassan"};
    string s3[] = {"Basheer", "Kamran"};
    string s4[] = {"Abdullah", "Ayesha", "Sana"};
    string s5[] = {"Fatima", "Saleem", "Saif", "Aftab"};
    string s6[] = {"Talha", "Khalid"};

    string codes[N] =
        {
            "CS1001", "CS102", "CS103",
            "CS104", "CS105", "CS502"};

    string *studentLists[N] =
        {
            s1, s2, s3, s4, s5, s6};

    int studentCounts[N] = {2, 1, 2, 3, 4, 2};

    // we create temporary course nodes
    for (int i = 0; i < N; i++)
    {
        courses[i] = new Node;

        courses[i]->courseCode = codes[i];
        courses[i]->students = studentLists[i];
        courses[i]->studentCount = studentCounts[i];
        courses[i]->next = NULL;
    }

    sort(courses, 0, N - 1);

    cout << "--- Sorted Courses ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << courses[i]->courseCode
             << " : " << courses[i]->studentCount
             << " students" << endl;
    }

    // insert sorted courses into hash table
    cout << "\n--- Inserting Courses ---\n";

    for (int i = 0; i < N; i++)
    {
        insert(
            courses[i]->courseCode,
            courses[i]->students,
            courses[i]->studentCount);
    }

    display();

    // release temporary sorting nodes
    for (int i = 0; i < N; i++)
    {
        delete courses[i];
    }

    clearTable();

    return 0;
}