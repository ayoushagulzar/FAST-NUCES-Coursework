/*
A university has 7 departments located in different buildings. The administration wants to
connect all departments through network cables.
Installing a cable between two departments has a specific cost. The university wants to connect
all departments while spending the minimum possible amount.
Develop a C++ program that:
    1. Represents departments as vertices and cable connections as weighted edges.
    2. Starts building the network from department 0.
    3. Selects the cheapest available connection between an already connected department and
       an unconnected department.
    4. Displays all selected connections and their costs.
    5. Calculates the minimum total installation cost.
    6. Ensures that all departments are connected without creating unnecessary cycles.
*/

#include <iostream>
using namespace std;

const int V = 7;
const int INF = 9999999;

int graph[V][V] = {0};
int key[V];
bool visited[V];
int parent[V];

void addEdge(int v1, int v2, int w)
{
    graph[v1][v2] = w;
    graph[v2][v1] = w;
}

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

void Prim()
{
    for (int i = 0; i < V; i++)
    {
        key[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    key[0] = 0;

    int totalCost = 0;
    int edgeCount = 0;

    cout << "\n--- MINIMUM SPANNING TREE ---\n";

    for (int i = 0; i < V; i++)
    {
        int u = findMinVertex();

        if (u == -1)
            break;

        visited[u] = true;

        if (parent[u] != -1)
        {
            cout << parent[u] << " - " << u
                 << " : " << graph[parent[u]][u] << endl;

            totalCost += graph[parent[u]][u];
            edgeCount++;
        }

        // update neighbouring vertices
        for (int v = 0; v < V; v++)
        {
            if (graph[u][v] != 0 && visited[v] == false)
            {
                if (graph[u][v] < key[v])
                {
                    key[v] = graph[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    if (edgeCount != V - 1)
    {
        cout << "\nNetwork cannot connect all departments!\n";
        return;
    }

    cout << "\nTotal Installation Cost: " << totalCost << endl;
}

int main()
{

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

    Prim();

    return 0;
}
