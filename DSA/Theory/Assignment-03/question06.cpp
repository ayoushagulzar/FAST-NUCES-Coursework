/*
A city administration is developing an Emergency Response Network to connect seven important
locations, including the Central Control Center, Police Station, Fire Station, Hospital, Rescue
Center, Power Station, and Communication Tower.

The administration wants to establish reliable connections between these locations while
minimizing infrastructure costs. Additionally, emergency vehicles must be able to travel between
locations using the shortest possible routes.

Each location is represented by a vertex, and the available roads connecting these locations are
represented by weighted, undirected edges. The weight of each edge represents the cost of
constructing a road (in millions) as well as the estimated travel distance (in kilometers),
assuming the same numerical weights are used for both purposes.

The following weighted, undirected graph represents the available road connections between the
seven locations. Each vertex represents a location, and the weight assigned to each edge
represents the construction cost and estimated travel distance between the connected locations.

The administration has assigned the following tasks to the network engineering team:

1. An emergency vehicle is currently located at the Central Control Center (Vertex 1), and it
   must reach the Communication Tower (Vertex 7) as quickly as possible. Apply Dijkstra's
   algorithm to determine the shortest distance from Vertex 1 to every other vertex. Show the
   distance table after each iteration, identify the predecessor of each vertex, and determine
   the shortest path from Vertex 1 to Vertex 7.

2. The administration wants to construct a minimum-cost network that connects all seven
   locations. Apply Prim's algorithm, starting from Vertex 1, to construct the Minimum
   Spanning Tree (MST). Show the selected edge at each step and calculate the total cost of
   the resulting MST.

3. The administration also wants an independent verification of the minimum-cost network.
   Apply Kruskal's algorithm to construct the MST. Show the edges in ascending order of
   weight, clearly identify which edges are selected and which are rejected due to cycle
   formation, and calculate the total cost of the resulting MST.

4. The engineering team observes that some connections have identical weights. Is it possible
   for Prim's and Kruskal's algorithms to produce different MSTs for this network? Justify
   your answer. If different MSTs are possible, identify the alternative edge selection and
   explain whether the total minimum cost changes.

Important Instructions:
- Consider the graph to be connected and undirected.
- Do not include cycles in the Minimum Spanning Tree.
- In Dijkstra's algorithm, show all distance updates and predecessor changes.
- In Prim's and Kruskal's algorithms, clearly show the order of edge selection.
- A valid MST must contain exactly (V-1) edges.
*/

#include <iostream>
using namespace std;

const int V = 7;
const int E = 12;
const int INF = 999999;

int dist[V];
int predecessor[V];
bool visited[V];

struct Edge
{
    int v1, v2, weight;
};

Edge edges[E];

void addEdge(int graph[V][V], int v1, int v2, int w)
{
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
            // if vertex is not visited and distance is smaller than minDist
            minDist = dist[i];
            minVertex = i;
        }
    }

    return minVertex;
}

void displayDistance()
{
    cout << "\nVertex\tDistance\tPredecessor\tVisited\n";

    for (int i = 0; i < V; i++)
    {
        cout << " " << i + 1 << "\t   ";

        if (dist[i] == INF)
            cout << "INF";
        else
            cout << dist[i];

        cout << "\t\t   ";

        if (predecessor[i] == -1)
            cout << "-";
        else
            cout << predecessor[i] + 1;

        cout << "\t\t";

        if (visited[i])
            cout << " Yes ";
        else
            cout << " No ";

        cout << endl;
    }
}

// TASK#01: Dijkstra's algorithm
void Dijkstra(int graph[V][V])
{
    for (int i = 0; i < V; i++)
    {
        dist[i] = INF;
        predecessor[i] = -1;
        visited[i] = false;
    }

    dist[0] = 0; // distance from source vertex to itself

    cout << "\n========== DIJKSTRA'S ALGORITHM ==========\n";

    // repeat for all vertices
    for (int count = 0; count < V; count++)
    {
        int v1 = findMinVertex();

        if (v1 == -1)
            break;

        // we mark selected vertex as visited because its shortest distance is finalized
        visited[v1] = true;

        cout << "\nSelected Vertex: " << v1 + 1 << endl;

        // we explore all neighbours of v1
        for (int v2 = 0; v2 < V; v2++)
        {
            // if edge exists between v1 and v2 and v2 is not visited
            if (graph[v1][v2] != 0 && visited[v2] == false)
            {
                // new distance = dist[v1] + weight
                int newDistance = dist[v1] + graph[v1][v2];

                // checking whether new distance is shorter than previous distance
                if (newDistance < dist[v2])
                {
                    cout << "Update Vertex " << v2 + 1 << ": "
                         << dist[v2] << " -> " << newDistance;

                    cout << ", Predecessor: ";

                    if (predecessor[v2] == -1)
                        cout << "None";
                    else
                        cout << predecessor[v2] + 1;

                    cout << " -> " << v1 + 1 << endl;

                    dist[v2] = newDistance;
                    predecessor[v2] = v1;
                }
            }
        }

        cout << "\nDistance Table After Iteration " << count + 1 << endl;

        displayDistance();
    }

    // Display final shortest distances and predecessors
    cout << "\n=========== Final Shortest Distances ===========\n";

    for (int i = 0; i < V; i++)
    {
        cout << "Vertex " << i + 1 << " = " << dist[i];

        cout << ", Predecessor = ";

        if (predecessor[i] == -1)
            cout << "None";
        else
            cout << predecessor[i] + 1;

        cout << endl;
    }

    // find shortest path from vertex 1 to vertex 7
    int path[V];
    int pathSize = 0;

    int current = 6;

    while (current != -1)
    {
        path[pathSize] = current;
        pathSize++;

        current = predecessor[current];
    }

    cout << "\nShortest Path from 1 to 7: ";

    for (int i = pathSize - 1; i >= 0; i--)
    {
        cout << path[i] + 1;

        if (i != 0)
            cout << " -> ";
    }

    cout << "\nShortest Distance: " << dist[6] << endl;
}

// TASK#02: Prim's algorithm
void Prim(int graph[V][V], int primMST[V][V])
{
    // initially no vertex is included in MST
    for (int i = 0; i < V; i++)
    {
        visited[i] = false;
    }

    visited[0] = true; // Start from vertex 1, mark as visited

    int edgeCount = 0;
    int totalCost = 0;

    cout << "\n========== PRIM'S ALGORITHM ==========\n";

    while (edgeCount < V - 1)
    {
        int minWeight = INF;
        int v1 = -1;
        int v2 = -1;

        // find minimum edge between visited and unvisited vertices
        for (int i = 0; i < V; i++)
        {
            // this will consider only those vertices which are included in MST
            if (visited[i])
            {
                for (int j = 0; j < V; j++)
                {
                    // neighbour is not already in MST and edge exists between both vertices
                    if (!visited[j] && graph[i][j] != 0)
                    {
                        if (graph[i][j] < minWeight)
                        {
                            // we are scanning all eligible edges and storing the smallest one
                            minWeight = graph[i][j];
                            v1 = i;
                            v2 = j;
                        }
                    }
                }
            }
        }

        // no edge found, means graph is disconnected
        if (v1 == -1)
        {
            cout << "MST does not exist (disconnected graph)" << endl;
            return;
        }

        cout << "Selected Edge: (" << v1 + 1 << ", "
             << v2 + 1 << ") Weight: " << minWeight << endl;

        // we add selected edge to Prim MST
        primMST[v1][v2] = 1;
        primMST[v2][v1] = 1;

        visited[v2] = true; // include new vertex in MST

        totalCost += minWeight;
        edgeCount++;
    }

    cout << "\nTotal Prim MST Cost: " << totalCost << " million\n";
    cout << "Total Edges: " << edgeCount << endl;
}

// THIS IS A HELPER FUNCTION FOR KRUSKAL ALGORITHM
//  Find root (ultimate parent) of a vertex
int findParent(int parent[], int v)
{
    // parent[v] stores the immediate parent
    // checks current vertex is not its own parent
    while (parent[v] != v)
    {
        v = parent[v];
    }

    return v;
}

// Combine two sets
bool unionSets(int parent[], int v1, int v2)
{
    // find the roots/parents of both vertices
    int p1 = findParent(parent, v1);
    int p2 = findParent(parent, v2);

    // if parents are same, cycle will be formed
    if (p1 == p2)
        return false;

    // combine sets by making one root the parent of other
    parent[p1] = p2;

    return true;
}

// Sort edges in ascending order using bubble sort
void sortEdges()
{
    for (int i = 0; i < E - 1; i++)
    {
        for (int j = 0; j < E - i - 1; j++)
        {
            if (edges[j].weight > edges[j + 1].weight)
            {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }
}

// TASK#03: Kruskal's algorithm
void Kruskal(int kruskalMST[V][V])
{
    int parent[V];

    // Initialize each vertex as its own parent
    for (int i = 0; i < V; i++)
    {
        parent[i] = i;
    }

    sortEdges();

    int edgeCount = 0;
    int totalCost = 0;

    cout << "\n========== KRUSKAL'S ALGORITHM ==========\n";

    cout << "\nEdges in Ascending Order:\n";

    for (int i = 0; i < E; i++)
    {
        cout << "(" << edges[i].v1 + 1 << ", "
             << edges[i].v2 + 1 << ") Weight: "
             << edges[i].weight << endl;
    }

    cout << "\nProcessing Edges:\n";

    for (int i = 0; i < E; i++)
    {
        int v1 = edges[i].v1;
        int v2 = edges[i].v2;
        int w = edges[i].weight;

        // if parents are different, no cycle will be formed
        if (unionSets(parent, v1, v2))
        {
            cout << "Selected: (" << v1 + 1 << ", "
                 << v2 + 1 << ") Weight: " << w << endl;

            // we add selected edge to Kruskal MST
            kruskalMST[v1][v2] = 1;
            kruskalMST[v2][v1] = 1;

            totalCost += w;
            edgeCount++;
        }
        else
        {
            cout << "Rejected: (" << v1 + 1 << ", "
                 << v2 + 1 << ") Weight: " << w << endl;
        }
    }

    cout << "\nTotal Edges Selected: " << edgeCount << endl;
    cout << "Total Kruskal MST Cost: " << totalCost << " million\n";
}

// Compare both MSTs
void compareMST(int primMST[V][V], int kruskalMST[V][V])
{
    bool same = true;

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            if (primMST[i][j] != kruskalMST[i][j])
            {
                same = false;
            }
        }
    }

    cout << "\n========== COMPARISON ANALYSIS ==========\n";

    if (same)
    {
        cout << "Both algorithms produced the same MST.\n";
    }
    else
    {
        cout << "The algorithms produced different MSTs.\n";
        cout << "Both MSTs have the same minimum total cost.\n";
    }
}

int main()
{
    int graph[V][V] = {0};

    // Add edges
    addEdge(graph, 0, 1, 2);
    addEdge(graph, 0, 2, 4);
    addEdge(graph, 0, 3, 1);
    addEdge(graph, 1, 3, 3);
    addEdge(graph, 1, 4, 10);
    addEdge(graph, 2, 3, 2);
    addEdge(graph, 2, 5, 5);
    addEdge(graph, 3, 4, 7);
    addEdge(graph, 3, 5, 8);
    addEdge(graph, 3, 6, 4);
    addEdge(graph, 4, 6, 6);
    addEdge(graph, 5, 6, 1);

    // Store edges for Kruskal's algorithm
    edges[0] = {0, 1, 2};
    edges[1] = {0, 2, 4};
    edges[2] = {0, 3, 1};
    edges[3] = {1, 3, 3};
    edges[4] = {1, 4, 10};
    edges[5] = {2, 3, 2};
    edges[6] = {2, 5, 5};
    edges[7] = {3, 4, 7};
    edges[8] = {3, 5, 8};
    edges[9] = {3, 6, 4};
    edges[10] = {4, 6, 6};
    edges[11] = {5, 6, 1};

    int primMST[V][V] = {0};
    int kruskalMST[V][V] = {0};

    Dijkstra(graph);

    Prim(graph, primMST);

    Kruskal(kruskalMST);

    compareMST(primMST, kruskalMST);

    return 0;
}

/*
TASK#04: Comparison of Prim's and Kruskal's Algorithms

Yes, Prim's and Kruskal's algorithms can produce different MSTs when a graph contains edges with identical
weights. However, for this particular graph, both algorithms produce the same MST.
Although some edges have equal weights, there is no alternative combination of edges that can produce
a different MST with the same minimum cost.

Both algorithms select the following edges:

- (1, 4) = 1
- (6, 7) = 1
- (1, 2) = 2
- (3, 4) = 2
- (4, 7) = 4
- (5, 7) = 6

The total minimum cost is:
1 + 1 + 2 + 2 + 4 + 6 = 16 million

Therefore, both algorithms produce the same MST with 6 edges and a total minimum cost of 16 million.
The MST is unique for this graph, so no alternative MST exists.
*/
