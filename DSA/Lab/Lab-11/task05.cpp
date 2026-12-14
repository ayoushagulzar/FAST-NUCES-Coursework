/*
A navigation company wants to develop a system that helps drivers find the shortest route
between different cities. Each road has a different distance, and drivers want to minimize their
total travelling distance.
The network contains 7 cities with the following road distances:
Connected Cities Distance
        0–1          4
        0–2          2
        1–2          1
        1–3          5
        2–3          8
        2–4          10
        3–4          2
        3–5          6
        4–5          3
Develop a C++ program that:
    1. Represents the road network as a weighted graph.
    2. Accepts a starting city from the user.
    3. Calculates the minimum distance from the source to every other city.
    4. Displays the actual shortest route to each destination.
    5. Identifies the destination requiring the maximum travelling distance.
*/

#include <iostream>
using namespace std;

const int V = 7;
const int INF = 9999999;

int graph[V][V] = {0};
int dist[V];
bool visited[V];
int parent[V];

void addEdge(int v1, int v2, int w)
{
    // graph[v1][v2] = weight, 0 -> no edge
    graph[v1][v2] = w;
    graph[v2][v1] = w;
}

int findMinVertex()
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
    // Initialize distance, visited and parent arrays
    for (int i = 0; i < V; i++)
    {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[source] = 0;

    // Repeat for all vertices
    for (int i = 0; i < V; i++)
    {
        int v1 = findMinVertex();

        if (v1 == -1)
            break;

        // we mark selected vertex as visited
        visited[v1] = true;

        // Explore all neighbours of v1
        for (int v2 = 0; v2 < V; v2++)
        {
            if (graph[v1][v2] != 0 && visited[v2] == false)
            {
                // we check whether a shorter distance is found
                if (dist[v1] + graph[v1][v2] < dist[v2])
                {
                    dist[v2] = dist[v1] + graph[v1][v2];
                    parent[v2] = v1;
                }
            }
        }
    }

    // Display shortest distances and routes
    cout << "\n--- Shortest Routes ---\n";

    int maxDistance = -1;
    int farthestCity = -1; // stores the city having max distance

    for (int i = 0; i < V; i++)
    {
        cout << "\nCity " << source << " to City " << i << ": ";

        if (dist[i] == INF)
        {
            cout << "Not reachable" << endl;
            continue;
        }

        // Store route backwards
        int path[V];   // stores the route
        int count = 0; // tracks how many cities are stored
        int current = i;

        while (current != -1)
        {
            path[count] = current;
            count++;
            current = parent[current];
        }

        //orignal array contains element in reverse order, therefore we traverse backward
        for (int j = count - 1; j >= 0; j--)
        {
            cout << path[j];

            if (j != 0)
                cout << " -> ";
        }

        cout << "\nMinimum Distance: " << dist[i] << endl;

        // we find destination with maximum shortest distance
        if (dist[i] > maxDistance)
        {
            maxDistance = dist[i];
            farthestCity = i;
        }
    }

    cout << "\n--- Maximum Travelling Distance ---\n";

    cout << "Destination City: " << farthestCity << endl;
    cout << "Maximum Distance: " << maxDistance << endl;
}

int main()
{
    int source;

    addEdge(0, 1, 4);
    addEdge(0, 2, 2);
    addEdge(1, 2, 1);
    addEdge(1, 3, 5);
    addEdge(2, 3, 8);
    addEdge(2, 4, 10);
    addEdge(3, 4, 2);
    addEdge(3, 5, 6);
    addEdge(4, 5, 3);

    cout << "Enter starting city (0-6): ";
    cin >> source;

    if (source < 0 || source >= V)
    {
        cout << "Invalid starting city!" << endl;
        return 0;
    }

    Dijkstra(source);

    return 0;
}
