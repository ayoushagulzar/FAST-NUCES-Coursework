/*
An electricity company wants to provide electricity to 8 residential areas. Several possible
cable connections exist between these areas, but installing every possible connection would be
expensive.
The company wants to establish a network that connects all residential areas using the minimum
total installation cost.
Develop a C++ program that:
    1. Represents residential areas as vertices in a weighted graph.
    2. Selects connections based on the minimum available cost.
    3. Maintains the selected connections as a growing network.
    4. Displays the final selected connections.
    5. Calculates the total installation cost.
    6. Allows the company to modify a connection cost and recalculate the network.
*/

#include <iostream>
using namespace std;

const int V = 8;
const int INF = 9999999;

int graph[V][V];
int key[V]; // min connection cost required
bool visited[V];
int parent[V];

void addEdge(int v1, int v2, int w)
{
    graph[v1][v2] = w;
    graph[v2][v1] = w;
}

// returns unvisited vertex with minimum key
int findMinVertex()
{
    int minCost = INF;
    int minVertex = -1;

    for (int i = 0; i < V; i++)
    {
        if (visited[i] == false && key[i] < minCost)
        {
            minCost = key[i];
            minVertex = i;
        }
    }

    return minVertex;
}

// Prim's Algorithm
void Prim()
{
    for (int i = 0; i < V; i++)
    {
        key[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    // we start from residential area 0
    key[0] = 0;

    int totalCost = 0;
    int edgeCount = 0;

    cout << "\n--- Minimum Spanning Tree ---\n";

    // Repeat until all vertices are selected
    for (int i = 0; i < V; i++)
    {
        int v1 = findMinVertex();

        if (v1 == -1)
            break;

        visited[v1] = true;

        // Print selected connection
        if (parent[v1] != -1)
        {
            cout << parent[v1] << " - " << v1
                 << " : " << graph[parent[v1]][v1] << endl;

            totalCost += graph[parent[v1]][v1];
            edgeCount++;
        }

        // Explore neighbours
        for (int v2 = 0; v2 < V; v2++)
        {
            if (graph[v1][v2] != 0 && visited[v2] == false)
            {
                if (graph[v1][v2] < key[v2])
                {
                    key[v2] = graph[v1][v2];
                    parent[v2] = v1;
                }
            }
        }
    }

    if (edgeCount != V - 1)
    {
        cout << "Network cannot connect all residential areas!" << endl;
        return;
    }

    cout << "\nTotal Installation Cost: " << totalCost << endl;
}

// Modify connection cost
void modifyCost(int v1, int v2, int newCost)
{
    if (v1 < 0 || v1 >= V || v2 < 0 || v2 >= V || v1 == v2 || graph[v1][v2] == 0 || newCost <= 0)
    {
        cout << "Invalid connection or cost!" << endl;
        return;
    }

    graph[v1][v2] = newCost;
    graph[v2][v1] = newCost;

    cout << "Connection cost updated successfully!" << endl;
}

int main()
{
    int choice;
    int v1, v2, newCost;

    // Initialize adjacency matrix
    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            graph[i][j] = 0;
        }
    }

    // Add possible cable connections
    addEdge(0, 1, 4);
    addEdge(0, 2, 3);
    addEdge(1, 2, 1);
    addEdge(1, 3, 2);
    addEdge(2, 3, 4);
    addEdge(2, 4, 5);
    addEdge(3, 4, 2);
    addEdge(3, 5, 3);
    addEdge(4, 5, 1);
    addEdge(4, 6, 6);
    addEdge(5, 6, 2);
    addEdge(5, 7, 4);
    addEdge(6, 7, 3);

    do
    {
        cout << "\n===== ELECTRICITY NETWORK =====\n";
        cout << "1. Display Minimum Spanning Tree\n";
        cout << "2. Modify Connection Cost\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            Prim();
            break;

        case 2:
            cout << "Enter connected areas (v1 v2): ";
            cin >> v1 >> v2;

            cout << "Enter new cost: ";
            cin >> newCost;

            modifyCost(v1, v2, newCost);
            break;

        case 3:
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 3);

    return 0;
}
