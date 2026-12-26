/*
Problem Description : Given an N x N adjacency matrix isConnected representing an
undirected graph of N nodes, where isConnected[i][j] == 1 indicates a direct connection
between node i and node j, count the total number of provinces (connected components).

for ex.
isConnected (3 nodes, 0-based) :
1 1 0
1 1 0
0 0 1

No. of provinces : 2

Note : countProvinces expects a 0-based N x N adjacency matrix (nodes 0 to N - 1) and
returns 0 for an empty matrix.
In main(), the matrix is built from a 1-based adjacency list (vertices 1 to 5) with an
empty dummy entry at index 0, so index 0 is counted as an extra isolated province
(outputting 2 instead of 1).
*/
#include <iostream>
using namespace std;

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

void bfs2(int startNode, vector<vector<int>> &adjacencyMatrix, vector<int> &visited)
{
    // vector<int> traversal;
    int n = adjacencyMatrix.size();

    queue<int> q;
    q.push(startNode);
    visited[startNode] = 1;

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        for (int neighbor = 0; neighbor < n; neighbor++)
        {
            if (adjacencyMatrix[node][neighbor] == 1 &&
                !visited[neighbor])
            {
                visited[neighbor] = 1;
                q.push(neighbor);
            }
        }
    }
}

/*
Algorithm Used : Breadth First Search (BFS) on Adjacency Matrix (Connected Components)
Intuition : Maintain a visited array and iterate through all nodes from 0 to N - 1.
Whenever an unvisited node is encountered, run BFS from that node to mark every node
in its connected component as visited and increment the province count.

Time Complexity : O(N^2)
Where N is the number of nodes (isConnected.size()), since BFS scans an entire row of
length N for each visited node.

Aux. Space Req. : O(N)
For the visited array and BFS queue.

Note : Expects an N x N symmetric (undirected) adjacency matrix using 0-based node
indices (0 to N - 1).
*/
int countProvinces(vector<vector<int>> &isConnected)
{
    int n = isConnected.size();
    vector<int> visited(n, 0);
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            bfs2(i, isConnected, visited);
            count++;
        }
    }
    return count;
}

int main()
{
    vector<vector<int>> adjacencyList = {{}, {2, 4}, {1, 3, 4}, {2, 5}, {1, 2, 5}, {3, 4}};

    vector<vector<int>> adjacencyMatrix = listToMatrix(adjacencyList);

    int ans = countProvinces(adjacencyMatrix);

    cout << "No. of provinces : " << ans;
    return 0;
}