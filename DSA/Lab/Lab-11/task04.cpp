/*
An internet service provider manages a network of 10 routers. Due to maintenance issues,
some routers have become disconnected from the remaining network.
The company wants to identify how many separate groups of connected routers currently exist.
Develop a C++ program that:
    1. Represents the router network as a graph.
    2. Identifies all separately connected groups.
    3. Displays the routers belonging to each group.
    4. Calculates the number of separate networks.
    5. Identifies the largest connected network.
*/

#include <iostream>
using namespace std;

const int V = 10;

// Adjacency List
struct Node
{
    int vertex;
    Node *next;
};

Node *head[V];

void insert(int v1, int v2)
{
    Node *newNode = new Node;
    newNode->vertex = v2;
    newNode->next = head[v1];
    head[v1] = newNode;
}

void addEdge(int v1, int v2)
{
    insert(v1, v2);
    insert(v2, v1);
}

void DFS(int current, bool visited[], int &count)
{
    visited[current] = true;
    cout << current << " ";
    count++;

    Node *temp = head[current];

    while (temp != NULL)
    {
        int neighbour = temp->vertex;
        // if neighbour is not visited
        if (visited[neighbour] == false)
        {
            DFS(neighbour, visited, count); // recursively visit neighbours
        }

        temp = temp->next;
    }
}

void connectedComponents()
{
    bool visited[V] = {false};

    int networks = 0;
    int largest = 0;
    int largestNetwork = 0;

    cout << "\n--- Separate Networks ---\n";

    for (int i = 0; i < V; i++)
    {
        if (visited[i] == false) // if router is not visited, we discovered new component
        {
            networks++;

            int count = 0; // records the no. of routers in each network

            cout << "Network " << networks << ": ";

            DFS(i, visited, count); // this visits every router connected to current router

            cout << endl;

            if (count > largest)
            {
                largest = count;
                largestNetwork = networks;
            }
        }
    }

    cout << "\nTotal Separate Networks: " << networks << endl;
    cout << "Largest Network: Network " << largestNetwork << endl;
    cout << "Number of Routers in Largest Network: " << largest << endl;
}

int main()
{
    int edges, v1, v2;

    for (int i = 0; i < V; i++)
    {
        head[i] = NULL;
    }

    cout << "Enter number of connections: ";
    cin >> edges;

    cout << "Enter router connections (0-9):\n";

    for (int i = 0; i < edges; i++)
    {
        cin >> v1 >> v2;

        if (v1 >= 0 && v1 < V && v2 >= 0 && v2 < V && v1 != v2)
        {
            addEdge(v1, v2);
        }
        else
        {
            cout << "Invalid connection!" << endl;
        }
    }

    connectedComponents();

    return 0;
}
