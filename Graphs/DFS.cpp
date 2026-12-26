/*
Problem Description : Given a graph represented as an adjacency list and a starting
node, return the Depth First Search (DFS) traversal order of all nodes reachable from
the starting node.

for ex.
adjacencyList = {{}, {2, 3}, {4, 5}, {6, 7}, {}, {}, {}, {}}, startNode = 1
(1-based graph where 1 -> [2, 3], 2 -> [4, 5], 3 -> [6, 7])

DFS Traversal : 1 3 7 6 2 5 4

Note : Uses 0-based indexing over adjacencyList (a 1-based graph requires a dummy empty
list at index 0). Only nodes reachable from startNode are visited (disconnected
components are ignored). Because neighbors are pushed onto a stack in forward order
and popped LIFO, neighbors are explored in reverse order of their appearance in
adjacencyList[node]. Assumes adjacencyList is non-empty and startNode and all neighbor
indices are in [0, adjacencyList.size() - 1].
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

/*
Algorithm Used : Iterative Depth First Search (Explicit Stack)
Intuition : Push startNode onto a stack and mark it visited. While the stack is not
empty, pop the top node, record it in the traversal list, and push all unvisited
neighbors onto the stack while marking them visited.

Time Complexity : O(V + E)
Where V is adjacencyList.size() (number of vertices) and E is the number of edges
(each reachable vertex and its adjacency list is visited once, plus O(V) for visited
initialization).

Aux. Space Req. : O(V)
For the visited array and explicit stack (plus O(V) for the returned traversal vector).

Note : Marks neighbors as visited when pushing onto the stack rather than when popping,
and explores neighbors in reverse order of adjacencyList[node]. Assumes 0 <= startNode
< adjacencyList.size() and valid neighbor indices.
*/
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