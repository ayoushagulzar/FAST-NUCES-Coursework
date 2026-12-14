/*
A smart city administration wants to develop a complete transportation management system
for 8 important locations. Different roads connect these locations, and every road has a different
travelling cost.
The administration requires a system that can explore the road network, identify possible circular
routes, calculate the shortest travelling distances, and determine the minimum cost required to
connect all locations.
Develop a menu-driven C++ application that provides the following facilities:
    1. Display the complete road network.
    2. Explore all locations level by level.
    3. Explore the network by following one path as deeply as possible before backtracking.
    4. Identify whether the road network contains a cycle.
    5. Calculate the shortest distance from a selected source location to all other locations.
    6. Display the actual shortest route between two selected locations.
    7. Generate a minimum-cost road network using one approach.
    8. Generate a minimum-cost road network using another approach.
    9. Compare the total costs produced by both approaches.
    10. Display the final selected connections.
*/

#include <iostream>
using namespace std;

const int V = 8;
const int MAX = 28;
const int INF = 9999999;

struct Edge
{
    int v1, v2, weight;
};

Edge edges[MAX];

int graph[V][V];
int roadCount = 0;

// For BFS
int q[V];
int front, rear, number;

// For Dijkstra
int dist[V];
int visited[V];
int parent[V];

// For Prim
int key[V];
int primParent[V];
bool primVisited[V];

Edge primEdges[V - 1];
int primCount = 0;
int primCost = 0;

// For Kruskal
Edge kruskalEdges[V - 1];
int kruskalCount = 0;
int kruskalCost = 0;

void addEdge(int v1, int v2, int w)
{
    graph[v1][v2] = w;
    graph[v2][v1] = w;

    edges[roadCount].v1 = v1;
    edges[roadCount].v2 = v2;
    edges[roadCount].weight = w;

    roadCount++;
}

void displayGraph()
{
    cout << "\n--- ROAD NETWORK ---\n\n";

    cout << "   ";
    for (int i = 0; i < V; i++)
        cout << i << "\t";

    cout << endl;

    for (int i = 0; i < V; i++)
    {
        cout << i << "  ";

        for (int j = 0; j < V; j++)
            cout << graph[i][j] << "\t";

        cout << endl;
    }
}

void BFS(int start)
{
    bool visited[V] = {false};

    front = 0;
    rear = -1;
    number = 0;

    q[++rear] = start;
    number++;
    visited[start] = true;

    cout << "\nBFS Traversal: ";

    while (number > 0)
    {
        int current = q[front];

        front = (front + 1) % V;
        number--;

        cout << current << " ";

        for (int i = 0; i < V; i++)
        {
            if (graph[current][i] != 0 && visited[i] == false)
            {
                rear = (rear + 1) % V;
                q[rear] = i;
                number++;

                visited[i] = true;
            }
        }
    }

    cout << endl;
}

void DFS(int current, bool visited[])
{
    visited[current] = true;

    cout << current << " ";

    for (int i = 0; i < V; i++)
    {
        if (graph[current][i] != 0 && visited[i] == false)
        {
            DFS(i, visited);
        }
    }
}

void displayDFS()
{
    bool visited[V] = {false};

    cout << "\nDFS Traversal: ";

    for (int i = 0; i < V; i++)
    {
        if (visited[i] == false)
            DFS(i, visited);
    }

    cout << endl;
}

bool checkCycle(int current, int par, bool visited[])
{
    visited[current] = true;

    for (int i = 0; i < V; i++)
    {
        if (graph[current][i] != 0)
        {
            if (visited[i] == false)
            {
                if (checkCycle(i, current, visited))
                    return true;
            }
            else if (i != par)
            {
                return true;
            }
        }
    }

    return false;
}

void detectCycle()
{
    bool visited[V] = {false};

    for (int i = 0; i < V; i++)
    {
        if (visited[i] == false)
        {
            if (checkCycle(i, -1, visited))
            {
                cout << "\nCycle Detected!\n";
                return;
            }
        }
    }

    cout << "\nNo Cycle Found!\n";
}

// minimum distance vertex for Dijkstra
int findMinDistVertex()
{
    int minDist = INF;
    int minVertex = -1;

    for (int i = 0; i < V; i++)
    {
        if (visited[i] == false && dist[i] < minDist)
        {
            minDist = dist[i];
            minVertex = i;
        }
    }

    return minVertex;
}

void Dijkstra(int source)
{
    for (int i = 0; i < V; i++)
    {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[source] = 0;

    for (int i = 0; i < V; i++)
    {
        int u = findMinDistVertex();

        if (u == -1)
            break;

        visited[u] = true;

        for (int v = 0; v < V; v++)
        {
            if (graph[u][v] != 0 && visited[v] == false)
            {
                if (dist[u] + graph[u][v] < dist[v])
                {
                    dist[v] = dist[u] + graph[u][v];
                    parent[v] = u;
                }
            }
        }
    }
}

void shortestDistances()
{
    int source;

    cout << "\nEnter source location (0-7): ";
    cin >> source;

    if (source < 0 || source >= V)
    {
        cout << "Invalid location!\n";
        return;
    }

    Dijkstra(source);

    cout << "\n--- SHORTEST DISTANCES ---\n";

    for (int i = 0; i < V; i++)
    {
        cout << "Location " << i << " : ";

        if (dist[i] == INF)
            cout << "Unreachable";
        else
            cout << dist[i];

        cout << endl;
    }
}

// actual shortest route
void shortestRoute()
{
    int source, destination;

    cout << "\nEnter source location: ";
    cin >> source;

    cout << "Enter destination location: ";
    cin >> destination;

    if (source < 0 || source >= V ||
        destination < 0 || destination >= V)
    {
        cout << "Invalid location!\n";
        return;
    }

    Dijkstra(source);

    if (dist[destination] == INF)
    {
        cout << "No route exists!\n";
        return;
    }

    int path[V];
    int count = 0;
    int current = destination;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    cout << "\nShortest Route: ";

    for (int i = count - 1; i >= 0; i--)
    {
        cout << path[i];

        if (i != 0)
            cout << " -> ";
    }

    cout << "\nTotal Travelling Cost: " << dist[destination] << endl;
}

//minimum key vertex for Prim
int findMinVertex()
{
    int minCost = INF;
    int minVertex = -1;

    for (int i = 0; i < V; i++)
    {
        if (primVisited[i] == false && key[i] < minCost)
        {
            minCost = key[i];
            minVertex = i;
        }
    }

    return minVertex;
}

bool Prim()
{
    for (int i = 0; i < V; i++)
    {
        key[i] = INF;
        primVisited[i] = false;
        primParent[i] = -1;
    }

    key[0] = 0;

    primCount = 0;
    primCost = 0;

    for (int i = 0; i < V; i++)
    {
        int u = findMinVertex();

        if (u == -1)
            break;

        primVisited[u] = true;

        if (primParent[u] != -1)
        {
            primEdges[primCount].v1 = primParent[u];
            primEdges[primCount].v2 = u;
            primEdges[primCount].weight = graph[primParent[u]][u];

            primCost += graph[primParent[u]][u];
            primCount++;
        }

        for (int v = 0; v < V; v++)
        {
            if (graph[u][v] != 0 && primVisited[v] == false)
            {
                if (graph[u][v] < key[v])
                {
                    key[v] = graph[u][v];
                    primParent[v] = u;
                }
            }
        }
    }

    return (primCount == V - 1);
}

// root of a vertex for Kruskal
int findParent(int parent[], int v)
{
    while (parent[v] != v)
    {
        v = parent[v];
    }

    return v;
}

//Bubble Sort
void sortEdges(Edge sorted[])
{
    for (int i = 0; i < roadCount - 1; i++)
    {
        for (int j = 0; j < roadCount - i - 1; j++)
        {
            if (sorted[j].weight > sorted[j + 1].weight)
            {
                Edge temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
}

bool Kruskal()
{
    int parent[V];

    for (int i = 0; i < V; i++)
        parent[i] = i;

    Edge sorted[MAX];

    for (int i = 0; i < roadCount; i++)
        sorted[i] = edges[i];

    sortEdges(sorted);

    kruskalCount = 0;
    kruskalCost = 0;

    for (int i = 0; i < roadCount && kruskalCount < V - 1; i++)
    {
        int v1 = sorted[i].v1;
        int v2 = sorted[i].v2;

        int p1 = findParent(parent, v1);
        int p2 = findParent(parent, v2);

        if (p1 != p2)
        {
            kruskalEdges[kruskalCount] = sorted[i];

            parent[p1] = p2;

            kruskalCost += sorted[i].weight;
            kruskalCount++;
        }
    }

    return (kruskalCount == V - 1);
}

void displayPrim()
{
    if (!Prim())
    {
        cout << "\nMST does not exist (disconnected graph)\n";
        return;
    }

    cout << "\n--- PRIM'S MST ---\n";

    for (int i = 0; i < primCount; i++)
    {
        cout << primEdges[i].v1 << " - "
             << primEdges[i].v2 << " : "
             << primEdges[i].weight << endl;
    }

    cout << "Total Prim Cost: " << primCost << endl;
}

void displayKruskal()
{
    if (!Kruskal())
    {
        cout << "\nMST does not exist (disconnected graph)\n";
        return;
    }

    cout << "\n--- KRUSKAL'S MST ---\n";

    for (int i = 0; i < kruskalCount; i++)
    {
        cout << kruskalEdges[i].v1 << " - "
             << kruskalEdges[i].v2 << " : "
             << kruskalEdges[i].weight << endl;
    }

    cout << "Total Kruskal Cost: " << kruskalCost << endl;
}

// Compare both approaches
void compareCosts()
{
    bool p = Prim();
    bool k = Kruskal();

    if (!p || !k)
    {
        cout << "\nCannot compare: MST does not exist!\n";
        return;
    }

    cout << "\nPrim's Total Cost: " << primCost << endl;
    cout << "Kruskal's Total Cost: " << kruskalCost << endl;

    if (primCost == kruskalCost)
        cout << "Both approaches produce the same minimum cost.\n";
    else
        cout << "Costs are different. Check the algorithms!\n";
}

void finalConnections()
{
    bool p = Prim();
    bool k = Kruskal();

    if (!p || !k)
    {
        cout << "\nCannot generate final network!\n";
        return;
    }

    cout << "\n--- FINAL SELECTED CONNECTIONS ---\n";

    cout << "\nUsing Prim's Algorithm:\n";

    for (int i = 0; i < primCount; i++)
    {
        cout << primEdges[i].v1 << " - "
             << primEdges[i].v2 << " : "
             << primEdges[i].weight << endl;
    }

    cout << "\nUsing Kruskal's Algorithm:\n";

    for (int i = 0; i < kruskalCount; i++)
    {
        cout << kruskalEdges[i].v1 << " - "
             << kruskalEdges[i].v2 << " : "
             << kruskalEdges[i].weight << endl;
    }

    cout << "\nMinimum Cost: " << primCost << endl;
}

int main()
{
    int choice;

    int e;

    cout << "Enter number of roads: ";
    cin >> e;

    if (e < 0 || e > MAX)
    {
        cout << "Invalid number of roads!\n";
        return 0;
    }

    cout << "\nEnter road connections and travelling costs:\n";

    for (int i = 0; i < e; i++)
    {
        int v1, v2, w;

        cin >> v1 >> v2 >> w;

        if (v1 < 0 || v1 >= V || v2 < 0 || v2 >= V ||
            v1 == v2 || w <= 0 || graph[v1][v2] != 0)
        {
            cout << "Invalid or duplicate road! Try again.\n";
            i--;
            continue;
        }

        addEdge(v1, v2, w);
    }

    do
    {
        cout << "\n========== TRANSPORTATION MANAGEMENT SYSTEM ==========\n";
        cout << "1. Display Road Network\n";
        cout << "2. BFS Traversal\n";
        cout << "3. DFS Traversal\n";
        cout << "4. Detect Cycle\n";
        cout << "5. Shortest Distances (Dijkstra)\n";
        cout << "6. Actual Shortest Route\n";
        cout << "7. Prim's Minimum Spanning Tree\n";
        cout << "8. Kruskal's Minimum Spanning Tree\n";
        cout << "9. Compare Both Costs\n";
        cout << "10. Display Final Connections\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            displayGraph();
            break;

        case 2:
        {
            int start;

            cout << "Enter starting location (0-7): ";
            cin >> start;

            if (start >= 0 && start < V)
                BFS(start);
            else
                cout << "Invalid location!\n";

            break;
        }

        case 3:
            displayDFS();
            break;

        case 4:
            detectCycle();
            break;

        case 5:
            shortestDistances();
            break;

        case 6:
            shortestRoute();
            break;

        case 7:
            displayPrim();
            break;

        case 8:
            displayKruskal();
            break;

        case 9:
            compareCosts();
            break;

        case 10:
            finalConnections();
            break;

        case 0:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
