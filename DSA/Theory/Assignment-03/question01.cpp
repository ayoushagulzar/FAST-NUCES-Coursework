/*
Babar memorizes vocabulary words and keeps a record of them. To check quickly whether a
word is already memorized, he wants to store his record in a hash table. He has already
memorized these 10 words: Kindness, Politeness, Understandable, Empathy, Knowledge,
Gratitude, Patience, Righteous, Appreciate, Easy.

Requirements:
1. Table setup: Create a hash table of initial size 20. Collisions must be resolved using double
hashing (open addressing), so each slot stores at most one word.

2. Hash function: Let S be the sum of the digits of your roll number (e.g., for “23K-1001”, S = 7).
For a word w, compute the key as key(w) = (sum of ASCII values of all characters in w) + S.
     Primary hash: h1(key) = key % tableSize
     Secondary hash: h2(key) = 7 - (key % 7)
     Probe sequence: index(i) = (h1(key) + i*h2(key)) % tableSize, for i = 0, 1, 2, ...

3. Sorting before insertion: Sort the words in ascending order of length using radix sort only.
Words of equal length keep their original order (stable sort). Then insert them into the table
in that sorted order.

4. Resizing: If the load factor (number of words / table size) exceeds 0.7 after an insertion,
resize the table to the next prime number greater than twice the current size and rehash all
existing words into the new table.

Operations to Implement:
    1. insert(word)
    2. search(word): returns the index and number of probes if found, otherwise “not memorized”
    3. display()
    5. Display: Print every occupied index of the table with the word stored there, its length, and
    the number of probes needed to place it. Also print the table size, the total number of words,
    and the current load factor.
    6. Test: Search for “Empathy” and “Courage” and report the results.
    7. Demonstrate the main function with all the functionalities.
*/

#include <iostream>
#include <string>
using namespace std;

int tableSize = 20;
const int S = 25; // roll no: 25K-3069
const float threshold = 0.7;

const int EMPTY = 0;
const int OCCUPIED = 1;

string *table;
int *status;
int *placementProbes; // this stores number of probes required to insert the word

int countKeys = 0;

int calculateKey(string word)
{
    int sum = 0;

    for (int i = 0; i < word.length(); i++)
    {
        sum += word[i];
    }

    return sum + S;
}

void initialize()
{
    table = new string[tableSize];
    status = new int[tableSize];
    placementProbes = new int[tableSize];

    for (int i = 0; i < tableSize; i++)
    {
        status[i] = EMPTY;
        placementProbes[i] = 0;
    }
}

// primary hash
int h1(int key)
{
    return key % tableSize;
}

// secondary hash
int h2(int key)
{
    return 7 - (key % 7);
}

// double hahsing function
int hashFunc(int key, int i)
{
    return (h1(key) + i * h2(key)) % tableSize;
}

//================ Sorting before insertion using radix sort ===================
void countSort(string word[], int exp)
{
    string output[10];
    int count[10] = {0};

    // count frequency of each digit
    for (int i = 0; i < 10; i++)
    {
        int length = word[i].length();
        int digit = (length / exp) % 10;

        count[digit]++;
    }

    // calculate cumulative frequency
    for (int i = 1; i < 10; i++)
    {
        count[i] += count[i - 1];
    }

    // place elements from right to left to maintain stability
    for (int i = 9; i >= 0; i--)
    {
        int length = word[i].length();
        int digit = (length / exp) % 10;

        output[count[digit] - 1] = word[i];
        count[digit]--;
    }

    // copy output back
    for (int i = 0; i < 10; i++)
    {
        word[i] = output[i];
    }
}

// radix sort
void sort(string word[])
{
    int maxLength = word[0].length();

    for (int i = 1; i < 10; i++)
    {
        if (word[i].length() > maxLength)
        {
            maxLength = word[i].length();
        }
    }

    for (int exp = 1; maxLength / exp > 0; exp *= 10)
    {
        countSort(word, exp);
    }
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

void insertwithoutRehash(string word)
{
    int key = calculateKey(word);

    for (int i = 0; i < tableSize; i++)
    {
        int index = hashFunc(key, i);

        if (status[index] == EMPTY)
        {
            table[index] = word;
            status[index] = OCCUPIED;

            placementProbes[index] = i + 1;

            countKeys++;
            return;
        }
    }
}

void rehash()
{
    string *oldTable = table;
    int *oldStatus = status;
    int *oldProbes = placementProbes;

    int oldSize = tableSize;

    // find new prime table size
    tableSize = getNextPrime();

    // allocate new arrays
    table = new string[tableSize];
    status = new int[tableSize];
    placementProbes = new int[tableSize];

    for (int i = 0; i < tableSize; i++)
    {
        status[i] = EMPTY;
        placementProbes[i] = 0;
    }

    countKeys = 0;

    // reinsert all existing words
    for (int i = 0; i < oldSize; i++)
    {
        if (oldStatus[i] == OCCUPIED)
        {
            insertwithoutRehash(oldTable[i]);
        }
    }

    // release old memory
    delete[] oldTable;
    delete[] oldStatus;
    delete[] oldProbes;
}

int search(string word, int &probes)
{
    int key = calculateKey(word);

    probes = 0;

    for (int i = 0; i < tableSize; i++)
    {
        int index = hashFunc(key, i);
        probes++;

        if (status[index] == EMPTY)
        {
            return -1;
        }

        if (status[index] == OCCUPIED && table[index] == word)
        {
            return index;
        }
    }

    return -1;
}

void insert(string word)
{
    int probes;

    if (search(word, probes) != -1)
    {
        cout << word << " already exists!" << endl;
        return;
    }

    int key = calculateKey(word);

    for (int i = 0; i < tableSize; i++)
    {
        int index = hashFunc(key, i);

        if (status[index] == EMPTY)
        {
            table[index] = word;
            status[index] = OCCUPIED;

            placementProbes[index] = i + 1;

            countKeys++;

            cout << word << " inserted successfully!" << endl;

            if ((double)countKeys / tableSize > threshold)
            {
                rehash();
            }

            return;
        }
    }

    cout << "Hash table is full!" << endl;
}

void display()
{
    cout << "\n============================================================\n";
    cout << "                        HASH TABLE                              ";
    cout << "\n============================================================\n";

    for (int i = 0; i < tableSize; i++)
    {
        if (status[i] == OCCUPIED)
        {
            cout << "Index: " << i
                 << " | Word: " << table[i]
                 << " | Length: " << table[i].length()
                 << " | Placement Probes: " << placementProbes[i]
                 << endl;
        }
    }

    cout << "\nTable Size: " << tableSize << endl;
    cout << "Total Words: " << countKeys << endl;

    cout << "Load Factor: "
         << (double)countKeys / tableSize << endl;
}

void clearTable()
{
    delete[] table;
    delete[] status;
    delete[] placementProbes;
}

int main()
{
    string words[10] =
        {
            "Kindness",
            "Politeness",
            "Understandable",
            "Empathy",
            "Knowledge",
            "Gratitude",
            "Patience",
            "Righteous",
            "Appreciate",
            "Easy"};

    initialize();

    // sort words by ascending length
    sort(words);

    cout << "--- Sorted Words ---" << endl;

    for (int i = 0; i < 10; i++)
    {
        cout << words[i] << " (" << words[i].length() << ")" << endl;
    }

    // insert sorted words
    cout << "\n---------- Insertion ----------\n";

    for (int i = 0; i < 10; i++)
    {
        insert(words[i]);
    }

    // display hash table
    display();

    // search for Empathy
    cout << "\n--- Searching Empathy ---\n";

    int probes;
    int index = search("Empathy", probes);

    if (index != -1)
    {
        cout << "Empathy found at index: " << index << endl;
        cout << "Number of probes: " << probes << endl;
    }
    else
    {
        cout << "Empathy: Not memorized!" << endl;
    }

    // search for Courage
    cout << "\n--- Searching Courage ---\n";

    index = search("Courage", probes);

    if (index != -1)
    {
        cout << "Courage found at index: " << index << endl;
        cout << "Number of probes: " << probes << endl;
    }
    else
    {
        cout << "Courage: Not memorized!" << endl;
    }

    clearTable();

    return 0;
}
