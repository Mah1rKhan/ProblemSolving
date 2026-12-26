/*
Problem Description : Given a strictly increasing target array arr of integers from
the stream 1 to n, return the sequence of stack operations ("Push" and "Pop") needed to
build arr from the stream.
At each integer i from 1 to n, push i onto the stack; if i is not in arr, immediately
pop it.

for ex.
arr = [1, 3], n = 3

Operations : ["Push", "Push", "Pop", "Push"]

Note : Assumes arr is strictly increasing with elements in the range [1, n]. Because
this implementation does not stop when all elements of arr are matched or check bounds
on arr[start], arr must be non-empty and its last element must equal n (otherwise
arr[start] goes out of bounds).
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

void display(vector<string> &stack)
{
    for (auto operation : stack)
    {
        cout << operation << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Linear Stream Simulation (Greedy Two-Pointer Matching)
Intuition : Use a pointer start for arr and iterate i from 1 to n. If arr[start]
equals i, push i and advance start; otherwise push and immediately pop i.

Time Complexity : O(n)
Where n is the upper bound of the integer stream [1, n].

Aux. Space Req. : O(1)
Excluding the output vector (O(n) including ans, up to 2n operations).

Note : Does not check start < arr.size() before indexing arr[start]; if arr is empty
or arr.back() < n, accessing arr[start] causes out-of-bounds access.
*/
vector<string> buildArray(vector<int> &arr, int n)
{
    vector<string> ans;
    int start = 0;

    for (int i = 1; i <= n; i++)
    {
        if (arr[start] == i)
        {
            ans.push_back("Push");
            start++;
        }
        else
        {
            ans.push_back("Push");
            ans.push_back("Pop");
        }
    }

    return ans;
}

int main()
{

    vector<int> arr = {2, 3, 6, 9};
    display(arr);

    // vector<string> operations = {"Push","Push","Pop","Push","Push","Push","Pop","Push","Pop",
    //     "Push","Push","Pop","Push","Pop","Push"};
    // display(operations);

    int n = 9;
    vector<string> ops = buildArray(arr, n);
    display(ops);

    return 0;
}