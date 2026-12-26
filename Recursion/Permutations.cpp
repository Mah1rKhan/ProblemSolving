/*
Problem Description : Given an array of integers, generate and return all possible
permutations (arrangements) of its elements.

for ex.
arr = {1, 2, 3}

Permutations :
1 2 3
1 3 2
2 1 3
2 3 1
3 1 2
3 2 1

Note : Treats elements by index rather than value, so duplicate elements in arr produce
duplicate permutations. For an empty array, returns a list containing one empty
permutation {{}}.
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

void display(vector<vector<int>> &arr)
{
    for (auto row : arr)
    {
        display(row);
    }
}

void f1(vector<int> &arr, vector<bool> &visited, vector<int> &permutation, vector<vector<int>> &ans)
{
    if (permutation.size() == arr.size())
    {
        ans.push_back(permutation);
        return;
    }

    for (int i = 0; i < arr.size(); i++)
    {
        if (!visited[i])
        {
            permutation.push_back(arr[i]);
            visited[i] = true;

            f1(arr, visited, permutation, ans);

            permutation.pop_back();
            visited[i] = false;
        }
    }
}

/*
Algorithm Used : Recursion and Backtracking (Visited Boolean Array)
Intuition : Maintain a visited boolean array to track which indices are already used in
the current permutation. At each recursive step, loop through arr, pick any unvisited
element, mark it visited, recurse to build the rest, and then backtrack by popping it
and unmarking visited. When permutation reaches arr.size(), add it to ans.

Time Complexity : O(N! * N)
Where N is arr.size() (generates N! permutations, scanning N elements at each
recursive call and copying N elements per completed permutation)

Aux. Space Req. : O(N)
For the visited array, current permutation vector, and recursion call stack (plus
O(N! * N) for the returned ans matrix storing all N! permutations)

Note : Does not deduplicate when arr contains repeated values.
*/
vector<vector<int>> permutations1(vector<int> &arr)
{
    vector<vector<int>> ans;
    vector<int> permutation;
    int n = arr.size();
    vector<bool> visited(n, false);

    f1(arr, visited, permutation, ans);

    return ans;
}

int main()
{
    vector<int> arr = {1, 2, 3};

    cout << "Array : ";
    display(arr);

    vector<vector<int>> permutations = permutations1(arr);

    cout << "Permutations :" << endl;

    display(permutations);

    return 0;
}