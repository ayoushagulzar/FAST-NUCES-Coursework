/*
A university wants to establish a communication network between its 6 departments. Each
department is represented by a vertex, and a direct communication link between two departments
is represented by an edge.
The administration wants to maintain information about which departments are directly
connected.
Develop a C++ program that:
    1. Represents the network using a 2D array.
    2. Allows the administration to add and remove connections.
    3. Displays the complete connectivity information.
    4. Identifies the department having the highest number of direct connections.
    5. Displays the total number of connections.
*/

#include <iostream>
using namespace std;

const int V = 6;

int graph[V][V] = {0};

void addConnection(int v1, int v2)
{
    graph[v1][v2] = 1;
    graph[v2][v1] = 1;

    cout << "Connection added successfully!\n";
}

void removeConnection(int v1, int v2)
{
    if (graph[v1][v2] == 0)
    {
        cout << "No connection exists!\n";
        return;
    }

    graph[v1][v2] = 0;
    graph[v2][v1] = 0;

    cout << "Connection removed successfully!\n";
}

void displayNetwork()
{
    cout << "\n--- Adjacency Matrix ---\n\n";

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            cout << graph[i][j] << " ";
        }
        cout << endl;
    }
}

void highestConnections()
{
    int maxConnections = 0;
    int department = 0;

    for (int i = 0; i < V; i++)
    {
        int count = 0;

        for (int j = 0; j < V; j++)
        {
            if (graph[i][j] == 1)
                count++;
        }

        if (count > maxConnections)
        {
            maxConnections = count;
            department = i;
        }
    }

    cout << "\nDepartment with highest connections: " << department + 1 << endl;
    cout << "Number of connections: " << maxConnections << endl;
}

void totalConnections()
{
    int count = 0;

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            if (graph[i][j] == 1)
                count++;
        }
    }

    // one unidirected graph = 2 connections
    cout << "\nTotal Connections: " << count / 2 << endl;
}

int main()
{
    // v1 and v2 are departments
    int choice, v1, v2;

    do
    {
        cout << "\n===== UNIVERSITY COMMUNICATION NETWORK =====\n";
        cout << "1. Add Connection\n";
        cout << "2. Remove Connection\n";
        cout << "3. Display Network\n";
        cout << "4. Department with Highest Connections\n";
        cout << "5. Total Connections\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter two departments (1-6): ";
            cin >> v1 >> v2;

            if (v1 >= 1 && v1 <= V && v2 >= 1 && v2 <= V && v1 != v2)
            {
                addConnection(v1 - 1, v2 - 1);
            }
            else
                cout << "Invalid department numbers!\n";

            break;

        case 2:
            cout << "Enter two departments (1-6): ";
            cin >> v1 >> v2;

            if (v1 >= 1 && v1 <= V && v2 >= 1 && v2 <= V && v1 != v2)
            {
                removeConnection(v1 - 1, v2 - 1);
            }
            else
                cout << "Invalid department numbers!\n";

            break;

        case 3:
            displayNetwork();
            break;

        case 4:
            highestConnections();
            break;

        case 5:
            totalConnections();
            break;

        case 0:
            cout << "Existing...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
