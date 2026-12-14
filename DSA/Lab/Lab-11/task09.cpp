/*
A college has 5 classrooms. Some classrooms are directly connected through corridors. The
administration wants to maintain a record of which classrooms are directly connected.
The connections are:
(0,1), (0,2), (1,3), (2,4)
Develop a C++ program that:
    1. Represents the classroom connectivity using an Adjacency Matrix.
    2. Displays the complete adjacency matrix.
    3. Allows the user to check whether two classrooms are directly connected.
    4. Calculates the number of direct connections for each classroom.
    5. Displays the classroom having the highest number of direct connections.
*/
#include <iostream>
using namespace std;

class Graph
{
    int vertices;
    int matrix[10][10];

public:
    Graph(int v)
    {
        vertices = v;

        for (int i = 0; i < vertices; i++)
        {
            for (int j = 0; j < vertices; j++)
            {
                matrix[i][j] = 0;
            }
        }
    }

    void addEdge(int u, int v)
    {
        matrix[u][v] = 1;
        matrix[v][u] = 1;
    }

    void display()
    {
        cout << "  ";

        for (int i = 0; i < vertices; i++)
            cout << i << " ";

        cout << endl;

        for (int i = 0; i < vertices; i++)
        {
            cout << i << " ";

            for (int j = 0; j < vertices; j++)
            {
                cout << matrix[i][j] << " ";
            }

            cout << endl;
        }
    }

    void checkConnection(int u, int v)
    {
        if (matrix[u][v] == 1)
            cout << "Classrooms are directly connected.\n";
        else
            cout << "Classrooms are not directly connected.\n";
    }

    void countConnections()
    {
        int maxConnections = 0;
        int count[10] = {0};

        cout << "\nDirect Connections:\n";

        for (int i = 0; i < vertices; i++)
        {
            for (int j = 0; j < vertices; j++)
            {
                if (matrix[i][j] == 1)
                    count[i]++;
            }

            cout << "Classroom " << i << ": " << count[i] << endl;

            if (count[i] > maxConnections)
                maxConnections = count[i];
        }

        cout << "\nClassrooms with highest connections: ";

        for (int i = 0; i < vertices; i++)
        {
            if (count[i] == maxConnections)
                cout << i << " ";
        }

        cout << "\nHighest number of connections: " << maxConnections << endl;
    }
};

int main()
{
    Graph g(5);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);

    cout << "Adjacency Matrix:\n";
    g.display();

    int u, v;

    cout << "\nEnter two classroom numbers to check connection: ";
    cin >> u >> v;

    if (u >= 0 && u < 5 && v >= 0 && v < 5)
        g.checkConnection(u, v);
    else
        cout << "Invalid classroom numbers!\n";

    g.countConnections();

    return 0;
}
