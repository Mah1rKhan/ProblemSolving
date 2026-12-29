#include <iostream>
using namespace std;

bool detectCycle(int sourceNode, vector<vector<int>> &adjacencyList, vector<int> &visited)
{
    visited[sourceNode] = 1;

    // q : {currNode, parentNode}

    queue<pair<int, int>> q;
    q.push({sourceNode, -1});

    // traverse using bfs

    while (!q.empty())
    {
        int currNode = q.front().first;
        int parentNode = q.front().second;

        q.pop();

        // check for neighbours

        for (auto neighbor : adjacencyList[currNode])
        {
            if (!visited[neighbor])
            {
                // currNode, parentNode
                q.push({neighbor, currNode});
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
        { // childNode, parentNode
            if (dfs(neighbor, currNode, adjacencyList, visited) == true)
            {
                return true;
            }
        }

        else if (visited[neighbor] && parentNode != neighbor)
        {
            return true;
        }
    }
    return false;
}
// Using DFS
bool hasCycle2(int V, vector<vector<int>> &adjacencyList)
{
    vector<int> visited(V, 0);

    for (int i = 0; i < V; i++)
    {
        if (!visited[i])
        {
            // call dfs for each connected component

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
    vector<vector<int>> adjacencyList = {{1, 3}, {0, 2}, {1}, {3, 0, 4}, {3, 5}, {4, 6}, {5, 3}};

    int nodes = adjacencyList.size();

    int ans = hasCycle2(nodes, adjacencyList);

    cout << ans;
    return 0;
}
