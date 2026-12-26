/*
Problem Description : Given two sorted arrays `arr1` and `arr2`, find the median of
the combined sorted array formed by merging both arrays. If the total number of
elements is odd, the median is the middle element; if even, it is the average of the
two middle elements.

for ex.
arr1 = [1, 2, 4, 8, 16, 32], arr2 = [1, 3, 9, 27, 81]

Median of Array1 and Array2 : 8
(Combined sorted array: [1, 1, 2, 3, 4, 8, 9, 16, 27, 32, 81])

Note : Both input arrays must be sorted in ascending (non-decreasing) order, with at
least one non-empty array (`arr1.size() + arr2.size() >= 1`). Duplicate elements are
preserved and counted separately.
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
Algorithm Used : Brute Force (Merge Step of Merge Sort)
Intuition : Use the merge algorithm used in merge sort and track elements at the
middle indices to check for the median condition. If total combined elements are even,
the median is the average of the two middle values; otherwise return the middle
element.

Time Complexity : O(N + M)
Where N = arr1.size() and M = arr2.size().

Aux. Space Req. : O(1)

Note : Requires both arrays to be sorted in ascending order. If both arrays are empty,
returns -1.0 instead of handling empty input. When N + M is even, `ele1 + ele2` is
added in `int` arithmetic before casting to `double`, which can overflow `int` for very
large values.
*/
double getMedian1(vector<int> &arr1, vector<int> &arr2)
{
    int n1 = arr1.size();
    int n2 = arr2.size();
    int n = n1 + n2;
    int ind1 = (n / 2), ind2 = (n / 2) - 1;
    int ele1 = -1, ele2 = -1;

    int i = 0, j = 0, count = 0;

    while (i < n1 && j < n2)
    {
        if (arr1[i] < arr2[j])
        {
            if (count == ind1)
            {
                ele1 = arr1[i];
            }
            if (count == ind2)
            {
                ele2 = arr1[i];
            }
            count++;
            i++;
        }

        else
        {
            if (count == ind1)
            {
                ele1 = arr2[j];
            }
            if (count == ind2)
            {
                ele2 = arr2[j];
            }
            count++;
            j++;
        }
    }

    while (i < n1)
    {
        if (count == ind1)
        {
            ele1 = arr1[i];
        }
        if (count == ind2)
        {
            ele2 = arr1[i];
        }
        count++;
        i++;
    }

    while (j < n2)
    {
        if (count == ind1)
        {
            ele1 = arr2[j];
        }
        if (count == ind2)
        {
            ele2 = arr2[j];
        }
        count++;
        j++;
    }

    if (n % 2 == 1)
    {
        return ele1;
    }
    return (double)(double(ele1 + ele2) / 2.0);
}

/*
Algorithm Used : Binary Search on Partition
Intuition : Apply binary search on the smaller array to partition both arrays such
that the left half has `(n1 + n2 + 1) / 2` elements and all left elements are <= right
elements (`l1 <= r2` and `l2 <= r1`). If the partition is valid, compute the median
using the boundary elements; otherwise adjust the search space.

Time Complexity : O(log(min(N, M)))
Where N = arr1.size() and M = arr2.size().

Aux. Space Req. : O(1)
At most one recursive swap call when N > M.

Note : Requires both arrays to be sorted in ascending order. Handles one empty array
safely, but if both arrays are empty, returns `(INT_MIN + INT_MAX) / 2.0` (-0.5). When
N + M is even, `max(l1, l2) + min(r1, r2)` is added in `int` arithmetic before casting
to `double`, which can overflow `int` for very large values.
*/
double getMedian2(vector<int> &arr1, vector<int> &arr2)
{
    int n1 = arr1.size(), n2 = arr2.size();
    if (n1 > n2)
    {
        return getMedian2(arr2, arr1);
    }

    int n = n1 + n2, low = 0, high = n1;
    int left = (n1 + n2 + 1) / 2;

    while (low <= high)
    {
        int mid1 = (low + (high - low) / 2);
        int mid2 = left - mid1;
        int l1 = INT_MIN, l2 = INT_MIN;
        int r1 = INT_MAX, r2 = INT_MAX;

        if (mid1 < n1)
            r1 = arr1[mid1];
        if (mid2 < n2)
            r2 = arr2[mid2];
        if (mid1 - 1 >= 0)
            l1 = arr1[mid1 - 1];
        if (mid2 - 1 >= 0)
            l2 = arr2[mid2 - 1];

        if (l1 <= r2 && l2 <= r1)
        {
            if (n % 2 == 1)
            {
                return max(l1, l2);
            }
            return ((double)(max(l1, l2) + min(r1, r2)) / 2.0);
        }

        else if (l1 > r2)
            high = mid1 - 1;

        else
            low = mid1 + 1;
    }

    return 0;
}

int main()
{

    vector<int> arr1 = {1, 2, 4, 8, 16, 32};
    vector<int> arr2 = {1, 3, 9, 27, 81};

    cout << "Array1 : ";
    display(arr1);
    cout << "Array2 : ";
    display(arr2);

    double median = getMedian2(arr1, arr2);

    cout << "Median of Array1 and Array2 : " << median;

    return 0;
}