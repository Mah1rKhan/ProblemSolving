/*
Problem Description : Given a graph represented as an adjacency list and a starting
node, return the Depth First Search (DFS) traversal order of all nodes reachable from
the starting node.

for ex.
adjacencyList = {{}, {2, 3}, {4, 5}, {6, 7}, {}, {}, {}, {}}, startNode = 1
(1-based graph where 1 -> [2, 3], 2 -> [4, 5], 3 -> [6, 7])

DFS Traversal : 1 3 7 6 2 5 4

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

// recursive DFS

void traverse(int node, vector<int> &traversal, vector<int> &visited,
              vector<vector<int>> &adjacencyList)
{
    visited[node] = 1;
    traversal.push_back(node);

    for (auto neighbor : adjacencyList[node])
    {
        if (!visited[neighbor])
        {
            traverse(neighbor, traversal, visited, adjacencyList);
        }
    }
}
vector<int> dfs(int startNode, vector<vector<int>> &adjacencyList)
{
    vector<int> traversal;
    int n = adjacencyList.size();

    vector<int> visited(n, 0);

    traverse(startNode, traversal, visited, adjacencyList);

    return traversal;
}

void display(vector<vector<int>> &adjacencyList)
{
    int nodes = adjacencyList.size();
    for (int u = 1; u <= nodes; ++u)
    {
        cout << u << ": ";
        for (int v : adjacencyList[u])
        {
            cout << v << ' ';
        }
        cout << '\n';
    }
}

int main()
{

    // vector<vector<int>> adjacencyList = {{}, {2, 4}, {1, 3, 4}, {2, 5}, {1, 2, 5}, {3, 4}};

    vector<vector<int>> adjacencyList = {{}, {2, 3}, {4, 5}, {6, 7}, {}, {}, {}, {}};

    int startNode = 1;
    vector<int> traversal = dfs(startNode, adjacencyList);

    cout << "DFS Traversal : ";
    display(traversal);

    return 0;
}