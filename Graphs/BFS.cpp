/*
Problem Description : Given a graph (as an adjacency list or an adjacency matrix) and a
starting node, find the Breadth First Search (BFS) traversal order of all nodes
reachable from the starting node.

for ex.
adjacencyList (1-based, index 0 unused) :
1 : 2 4
2 : 1 3 4
3 : 2 5
4 : 1 2 5
5 : 3 4
startNode = 1

BFS Traversal : 1 2 4 3 5

Note : Only visits nodes reachable from startNode (disconnected components are not
traversed). Assumes startNode is a valid index within [0, V - 1]. main() uses 1-based
vertices (1 to 5) with an empty entry at index 0.
*/
#include <iostream>

using namespace std;

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void display(vector<vector<int>> &adjacencyList)
{
    int nodes = adjacencyList.size();
    for (int u = 1; u <= nodes; ++u)
    {
        std::cout << u << ": ";
        for (int v : adjacencyList[u])
        {
            std::cout << v << ' ';
        }
        std::cout << '\n';
    }
}

/*
Algorithm Used : Breadth First Search (BFS) using Adjacency List
Intuition : Use a queue and a visited array to explore nodes level by level starting
from startNode. Push startNode into the queue and mark it visited. While the queue is
not empty, pop the front node, add it to the traversal, and enqueue all its unvisited
neighbors from the adjacency list while marking them visited.

Time Complexity : O(V + E)
Where V is the number of vertices (adjacencyList.size()) and E is the number of edges.

Aux. Space Req. : O(V)
For the visited array, queue, and traversal output.

Note : Traverses only the connected component containing startNode; neighbor visit
order follows adjacencyList[node].
*/
vector<int> bfs1(int startNode, vector<vector<int>> &adjacencyList)
{
    vector<int> traversal;
    int n = adjacencyList.size();

    vector<int> visited(n, 0);

    queue<int> q;
    q.push(startNode);
    visited[startNode] = 1;

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        traversal.push_back(node);

        for (auto it : adjacencyList[node])
        {
            if (!visited[it])
            {
                q.push(it);
                visited[it] = 1;
            }
        }
    }
    return traversal;
}

vector<vector<int>> listToMatrix(const vector<vector<int>> &adjacencyList)
{
    // Initialize n x n matrix with 0s
    int n = adjacencyList.size();
    vector<vector<int>> adjacencyMatrix(n, vector<int>(n, 0));

    // Populate the matrix
    for (int u = 0; u < n; ++u)
    {
        for (int v : adjacencyList[u])
        {
            adjacencyMatrix[u][v] = 1;
        }
    }

    return adjacencyMatrix;
}

/*
Algorithm Used : Breadth First Search (BFS) using Adjacency Matrix
Intuition : Use a queue and a visited array to explore nodes level by level starting
from startNode. Push startNode into the queue and mark it visited. While the queue is
not empty, pop the front node, add it to the traversal, and scan its entire row in the
adjacency matrix to enqueue and mark any unvisited adjacent neighbors.

Time Complexity : O(V^2)
Where V is the number of vertices (adjacencyMatrix.size()), as each visited node scans
an entire row of length V.

Aux. Space Req. : O(V)
For the visited array, queue, and traversal output (excluding the input matrix).

Note : Traverses only the connected component containing startNode; neighbor visit
order follows ascending vertex index (0 to V - 1).
*/
vector<int> bfs2(int startNode, vector<vector<int>> &adjacencyMatrix)
{
    vector<int> traversal;
    int n = adjacencyMatrix.size();
    vector<int> visited(n, 0);

    queue<int> q;
    q.push(startNode);
    visited[startNode] = 1; // Mark visited when pushing

    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        traversal.push_back(node);

        // Only scan the row for the current 'node'
        for (int neighbor = 0; neighbor < n; neighbor++)
        {
            if (adjacencyMatrix[node][neighbor] == 1 && !visited[neighbor])
            {
                visited[neighbor] = 1; // Mark visited immediately
                q.push(neighbor);
            }
        }
    }
    return traversal;
}

int main()
{
    vector<vector<int>> adjacencyList = {{}, {2, 4}, {1, 3, 4}, {2, 5}, {1, 2, 5}, {3, 4}};

    int n = adjacencyList.size();

    vector<vector<int>> adjacencyMatrix = listToMatrix(adjacencyList);

    int startNode = 1;

    vector<int> traversal1 = bfs1(startNode, adjacencyList);

    cout << "BFS Traversal Using Adjacency List   : ";
    display(traversal1);

    vector<int> traversal2 = bfs2(startNode, adjacencyMatrix);

    cout << "BFS Traversal Using Adjacency Matrix : ";
    display(traversal2);

    return 0;
}