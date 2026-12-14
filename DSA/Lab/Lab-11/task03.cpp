/*
An emergency response team operates in a city containing 8 important locations. Roads
connect different locations, and an ambulance must travel from the central hospital (location 0)
to other locations.
The rescue department wants to determine the minimum number of road connections required to
reach every location.
Develop a C++ program that:
    1. Represents the city as a graph.
    2. Starts exploring from location 0.
    3. Visits nearby locations before exploring locations farther away.
    4. Displays the order in which locations are visited.
    5. Calculates the minimum number of roads required to reach each location.
    6. Displays the route to a specified destination.
*/

#include <iostream>
using namespace std;

const int V = 8; // max capacity of queue

// adjacency list
struct Node
{
    int vertex;
    Node *next;
};

Node *head[V] = {NULL};

// queue implementation using array
int Q[V];
int front = 0;
int rear = -1;
int number = 0; // current number of elements

bool isEmpty()
{
    return (number == 0);
}

bool isFull()
{
    return (number == V);
}

// insert element into queue
void Enqueue(int value)
{
    if (isFull())
    {
        cout << "Queue is full!" << endl;
        return;
    }

    rear = (rear + 1) % V;
    Q[rear] = value;
    number++;
}

// remove element from queue
int Dequeue()
{
    if (isEmpty())
    {
        cout << "Queue is empty!" << endl;
        return -1;
    }

    int value = Q[front];
    front = (front + 1) % V;
    number--;

    return value;
}

// insert neighbour into adj list
void insert(int v1, int v2)
{
    Node *newNode = new Node;
    newNode->vertex = v2;
    newNode->next = head[v1];
    head[v1] = newNode;
}

// add undirected edge
void addEdge(int v1, int v2)
{
    insert(v1, v2);
    insert(v2, v1);
}

void BFS(int start)
{
    bool visited[V] = {false};

    int dist[V]; // stores min no. of road from location 0
    int parent[V];

    // we initialize distance and parent arrays
    for (int i = 0; i < V; i++)
    {
        dist[i] = -1;   // location not reached
        parent[i] = -1; // parent not assigned
    }

    // insert starting vertex into queue
    Enqueue(start);
    visited[start] = true; // mark that vertex visited
    dist[start] = 0;

    cout << "\n--- BFS Traversal ---\n";

    // we process the vertices until the queue becomes empty
    while (!isEmpty())
    {
        int current = Dequeue();
        cout << current << " ";

        Node *temp = head[current]; // this points to first neighbour of current vertex

        // check all neighbours
        while (temp != NULL)
        {
            int neighbour = temp->vertex;

            // we only process neighbour if it is not visited (prevent duplicate visit)
            if (visited[neighbour] == false)
            {

                //mark it visited
                visited[neighbour] = true;

                dist[neighbour] = dist[current] + 1; //this mean distance of neighbour is one more than distance of current
                parent[neighbour] = current; //store parent

                Enqueue(neighbour); //add to queue
            }

            temp = temp->next;
        }
    }

    cout << endl;

    cout << "\n--- Minimum Roads from Location 0 ---\n";

    for (int i = 0; i < V; i++)
    {
        cout << "Location " << i << " : ";

        if (dist[i] == -1)
            cout << "Not reachable";
        else
            cout << dist[i] << " roads";

        cout << endl;
    }

    int destination; //dest whose shortest route we want to find

    cout << "\nEnter destination location (0-7): ";
    cin >> destination;

    if (destination < 0 || destination >= V)
    {
        cout << "Invalid destination!" << endl;
        return;
    }

    if (dist[destination] == -1)
    {
        cout << "Destination is not reachable!" << endl;
        return;
    }

    // if destination is reachable construct route
    int path[V]; //stores route
    int count = 0; //tracks how many vertices are stored

    int current = destination;

    while (current != -1)
    {
        path[count] = current;
        count++;

        current = parent[current];
    }

    cout << "\n--- Shortest Route ---\n";

    for (int i = count - 1; i >= 0; i--)
    {
        cout << path[i];

        if (i != 0)
            cout << " -> ";
    }

    cout << "\nMinimum Roads: " << dist[destination] << endl;
}

int main()
{
    int roads, v1, v2;

    cout << "Enter number of roads: ";
    cin >> roads;

    cout << "Enter road connections (0-7):\n";

    for (int i = 0; i < roads; i++)
    {
        cin >> v1 >> v2;

        if (v1 >= 0 && v1 < V && v2 >= 0 && v2 < V && v1 != v2)
        {
            addEdge(v1, v2);
        }
        else
        {
            cout << "Invalid connection!" << endl;
            i--;
        }
    }

    BFS(0);

    return 0;
}
