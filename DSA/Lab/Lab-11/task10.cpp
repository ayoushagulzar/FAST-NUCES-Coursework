/*
A university library has 6 different sections connected through passages. A student enters
the library from section 0 and wants to explore all accessible sections systematically.
The connections are:
(0,1), (0,2), (1,3), (1,4), (2,5)
Develop a C++ program that:
    1. Represents library sections using an Adjacency List.
    2. Displays all directly connected sections.
    3. Starts exploring from section 0.
    4. Visits neighboring sections before moving to farther sections.
    5. Displays the traversal sequence.
    6. Counts the total number of sections visited.
*/
#include <iostream>
using namespace std;

class Graph
{
    int vertices;
    int adj[10][10];
    int degree[10];

public:
    Graph(int v)
    {
        vertices = v;

        for (int i = 0; i < vertices; i++)
        {
            degree[i] = 0;
        }
    }

    void addEdge(int u, int v)
    {
        adj[u][degree[u]++] = v;
        adj[v][degree[v]++] = u;
    }

    void display()
    {
        cout << "\nAdjacency List:\n";

        for (int i = 0; i < vertices; i++)
        {
            cout << i << " -> ";

            for (int j = 0; j < degree[i]; j++)
            {
                cout << adj[i][j] << " ";
            }

            cout << endl;
        }
    }

    void BFS(int start)
    {
        int visited[10] = {0};
        int queue[10];

        int front = 0;
        int rear = -1;
        int count = 0;

        visited[start] = 1;
        queue[++rear] = start;

        cout << "\nBFS Traversal: ";

        while (front <= rear)
        {
            int current = queue[front++];

            cout << current << " ";
            count++;

            for (int i = 0; i < degree[current]; i++)
            {
                int neighbor = adj[current][i];

                if (visited[neighbor] == 0)
                {
                    visited[neighbor] = 1;
                    queue[++rear] = neighbor;
                }
            }
        }

        cout << "\nTotal sections visited: " << count << endl;
    }
};

int main()
{
    Graph g(6);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);

    g.display();

    g.BFS(0);

    return 0;
}
