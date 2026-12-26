/*
Problem Description : Given an integer array, find all the leader elements in it.
An element is called a leader if every element to its right is strictly smaller than it.

for ex.
arr = [10, 22, 12, 3, 0, 6]

Leaders : [22, 12, 6]

Note : The last element of a non-empty array is always a leader because there are no
elements to its right. Duplicate maximums are not both leaders (if an equal element
appears to the right, the earlier one is not a leader). Leaders are returned in
left-to-right order, and an empty array returns an empty vector.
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
Algorithm Used : Brute Force (Nested Loops)
Intuition : Check every element ahead of the current element; if no larger or equal
element is found, the current element is a leader.

Time Complexity : O(N^2)
Where N is the size of arr.

Aux. Space Req. : O(1)
Excluding the output vector (O(N) worst case including result).
*/
vector<int> arrayLeaders1(vector<int> &arr)
{
    vector<int> result;
    int n = arr.size();
    for (int i = 0; i < n; i++)
    {
        bool flag = false;
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] >= arr[i])
            {
                flag = true;
                break;
            }
        }
        if (flag == false)
        {
            result.push_back(arr[i]);
        }
    }
    return result;
}

/*
Algorithm Used : Right-to-Left Running Maximum
Intuition : Start from the right and find the running max element; every new max
element is a leader, then reverse the collected leaders.

Time Complexity : O(N)
Where N is the size of arr (single backward pass plus reversing result).

Aux. Space Req. : O(1)
Excluding the output vector (O(N) worst case including result).

Note : Initializes MAX to INT_MIN and checks arr[i] > MAX, so an element equal to
INT_MIN will be skipped if no larger element to its right has updated MAX yet.
*/
vector<int> arrayLeaders2(vector<int> &arr)
{
    int n = arr.size();
    vector<int> result;
    int MAX = INT_MIN;
    for (int i = n - 1; i >= 0; i--)
    {
        if (arr[i] > MAX)
        {
            MAX = max(arr[i], MAX);
            result.push_back(MAX);
        }
    }
    reverse(result.begin(), result.end());
    return result;
}

int main()
{
    vector<int> arr = {10, 22, 12, 3, 0, 6};

    cout << "Array is : ";
    display(arr);

    vector<int> leaders = arrayLeaders2(arr);

    cout << "Leaders in array are : ";
    display(leaders);

    return 0;
}