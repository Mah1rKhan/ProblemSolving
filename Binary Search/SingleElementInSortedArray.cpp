/*
Problem Description : Given a sorted array where every element appears exactly twice
except for one element that appears only once, find and return that single element.

for ex.
arr = [1, 1, 2, 2, 3, 3, 4, 4, 5, 6, 6]

Single Element : 5

Note : Assumes the array is non-empty, sorted, and contains an odd number of elements
with exactly one unique element and all others appearing in pairs.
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
Algorithm Used : Binary Search (Index Parity)
Intuition : First handle edge cases where n == 1 or the single element is at index 0
or n - 1, then binary search over [1, n - 2]. Before the single element, pairs start at
even indices (arr[even] == arr[even + 1]); after it, pairs start at odd indices
(arr[odd] == arr[odd + 1]). Use mid's parity and comparison with arr[mid + 1] to move
low or high until the loop ends, and return arr[low].

Time Complexity : O(log N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Fails on an empty array (N == 0). Requires the array to be sorted with every
element appearing twice except one. Uses (low + high) / 2, which may overflow for
extremely large arrays.
*/
int singleElement(vector<int> &arr)
{
    int n = arr.size();

    if (n == 1)
    {
        return arr[0];
    }

    if (arr[0] != arr[1])
    {
        return arr[0];
    }

    if (arr[n - 1] != arr[n - 2])
    {
        return arr[n - 1];
    }

    int low = 1, high = n - 2;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        if (mid % 2 == 0)
        {
            if (arr[mid] == arr[mid + 1])
            {
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }

        else
        {
            if (arr[mid] == arr[mid + 1])
            {
                high = mid - 1;
            }
            else
            {
                low = mid + 1;
            }
        }
    }
    return arr[low];
}

int main()
{
    vector<int> arr = {1, 1, 2, 2, 3, 3, 4, 4, 5, 6,6};
    display(arr);

    int singleEle = singleElement(arr);

    cout << "Single Element : " << singleEle << endl;

    return 0;
}