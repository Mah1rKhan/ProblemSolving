/*
Problem Description : Given an integer array, move all zeroes to the end of the array
in-place while preserving the relative order of all non-zero elements.

for ex.
arr = {1, 2, 0, 0, 2, 0, 3}

output :
1 2 2 3 0 0 0

Note : Modifies the array in-place. Preserves relative order of non-zero elements
(supports both positive and negative non-zero integers).
*/
#include <iostream>
using namespace std;

void display(vector<int> &v)
{
    for (auto x : v)
    {
        cout << x << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Temporary Array (Two-Pass Copy)
Intuition : Use a temporary array to store the non-zero elements in order. Push the
non-zero elements first into the original array, then fill the remaining positions
with zeroes.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(N)
In the worst case when there are no zeroes.

Note : Modifies the array in-place.
*/

void moveZeroesToEnd1(vector<int> &arr)
{
    vector<int> temp;
    for (int i = 0; i < arr.size(); i++)
    {
        if (arr[i] != 0)
        {
            temp.push_back(arr[i]);
        }
    }

    for (int i = 0; i < temp.size(); i++)
    {
        arr[i] = temp[i];
    }
    for (int i = temp.size(); i < arr.size(); i++)
    {
        arr[i] = 0;
    }
}

/*
Algorithm Used : Two Pointers (In-Place Swap)
Intuition : Use a two-pointer approach with one pointer pointing to the first zero and
a second pointer for traversal. Whenever we find a non-zero element, swap the values at
the first and second pointers and advance the first pointer.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Modifies the array in-place. Requires at least one 0 in a non-empty array; if no
0 is present, j stays -1 and swap(arr[i], arr[j]) accesses arr[-1] out of bounds.
*/

void moveZeroesToEnd2(vector<int> &arr)
{
    int j = -1;
    for (int i = 0; i < arr.size(); i++)
    {
        if (arr[i] == 0)
        {
            j = i;
            break;
        }
    }

    for (int i = j + 1; i < arr.size(); i++)
    {
        if (arr[i] != 0)
        {
            swap(arr[i], arr[j]);
            j++;
        }
    }
}

int main()
{
    vector<int> arr = {1, 2, 0, 0, 2, 0, 3};

    cout << "Original Array : ";
    display(arr);

    cout << "Array after moving zeroes to end : ";
    moveZeroesToEnd2(arr);
    display(arr);
}