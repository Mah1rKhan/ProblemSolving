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

vector<int> dfs(int startNode, vector<vector<int>> &adjacencyList)
{
    vector<int> traversal;
    int n = adjacencyList.size();

    vector<int> visited(n, 0);

    stack<int> st;
    st.push(startNode);
    visited[startNode] = 1;

    while (!st.empty())
    {
        int node = st.top();
        st.pop();
        traversal.push_back(node);

        for (auto it : adjacencyList[node])
        {
            if (!visited[it])
            {
                st.push(it);
                visited[it] = 1;
            }
        }
    }
    return traversal;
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

int main()
{
    int nodes = 5;

    // vector<vector<int>> adjacencyList = {{}, {2, 4}, {1, 3, 4}, {2, 5}, {1, 2, 5}, {3, 4}};

    nodes = 7;
    vector<vector<int>> adjacencyList = {{}, {2, 3}, {4, 5}, {6, 7}, {}, {}, {}, {}};

    int startNode = 1;
    vector<int> traversal = dfs(startNode, adjacencyList);

    cout << "DFS Traversal : ";
    display(traversal);

    return 0;
}