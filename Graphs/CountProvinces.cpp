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