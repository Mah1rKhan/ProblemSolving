#include <iostream>
using namespace std;

bool detectCycle(int sourceNode, vector<vector<int>> &adjacencyList, vector<int> &visited)
{
    // q = {node , parentNode}
    queue<pair<int, int>> q;

    q.push({sourceNode, -1});
    visited[sourceNode] = 1;

    while (!q.empty())
    {
        int node = q.front().first;
        int parentNode = q.front().second;
        q.pop();

        for (auto neighbor : adjacencyList[node])
        {
            if (!visited[neighbor])
            {
                // currentNode , parentNode
                q.push({neighbor, node});
                visited[neighbor] = 1;
            }

            else if (parentNode != neighbor)
            {
                return true;
            }
        }
    }
    return false;
}

// Using BFS : Breadth First Search

// Time Complexity : O(V + 2E)
// Aux. Space Req. : O(2V)
bool hasCycle1(int V, vector<vector<int>> &adjacencyList)
{

    vector<int> visited(V, 0);

    for (int i = 0; i < V; i++)
    {
        if (!visited[i])
        {
            bool result = detectCycle(i, adjacencyList, visited);

            if (result == true)
            {
                return true;
            }
        }
    }
    return false;
}

bool dfs(int currNode, int parentNode, vector<vector<int>> &adjacencyList,
         vector<int> &visited)
{
    visited[currNode] = 1;

    for (auto neighbor : adjacencyList[currNode])
    {
        if (!visited[neighbor])
        {
            if (dfs(neighbor, currNode, adjacencyList, visited) == true)
            {
                return true;
            }
        }

        else if (visited[neighbor] && neighbor != parentNode)
        {
            return true;
        }
    }

    return false;
}

// Using DFS : Depth First Search

// Time Complexity : O(V + 2E)
// Aux. Space Req. : O(2V)

bool hasCycle2(int V, vector<vector<int>> &adjacencyList)
{
    vector<int> visited(V, 0);

    for (int i = 0; i < V; i++)
    {
        if (!visited[i])
        {
            if (dfs(i, -1, adjacencyList, visited) == true)
            {
                return true;
            }
        }
    }
    return false;
}

int main()
{
    // vector<vector<int>> adjacencyList = {{1, 3}, {0, 2}, {1}, {0, 6, 4}, {3, 5}, {4, 6}, {5, 3}};

    // vector<vector<int>> adjacencyList = {{1}, {0, 2}, {1, 3}, {2}, {5, 6}, {4}, {4}, {8, 9}, {7, 9}, {7, 8}};

    vector<vector<int>> adjacencyList = {{1}, {0, 2}, {1, 3}, {2}, {5, 6}, {4}, {4}, {8}, {7}};

    int V = adjacencyList.size();

    bool ans = hasCycle2(V, adjacencyList);

    cout << ans;

    return 0;
}