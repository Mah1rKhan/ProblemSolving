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
bool hasCycle(int V, vector<vector<int>> &adjacencyList)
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
int main()
{
    vector<vector<int>> adjacencyList = {{1, 3}, {0, 2}, {1}, {3, 0, 4}, {3, 5}, {4, 6}, {5, 3}};

    int nodes = adjacencyList.size();

    int ans = hasCycle(nodes, adjacencyList);

    cout << ans;
    return 0;
}
