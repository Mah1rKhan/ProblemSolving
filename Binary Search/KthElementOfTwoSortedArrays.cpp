/*
Problem Description : Given two sorted arrays `arr1` and `arr2` and an integer `k`,
find the k-th smallest element (1-based) in the sorted combination of both arrays.

for ex.
arr1 = [1, 2, 4, 8, 16, 32], arr2 = [1, 3, 9, 27, 81], k = 10

10th Element after sorted combination of Arr1 and Arr2 : 32
(Combined sorted array: [1, 1, 2, 3, 4, 8, 9, 16, 27, 32, 81])

Note : Both input arrays must be sorted in ascending (non-decreasing) order. `k` uses
1-based indexing (`1 <= k <= arr1.size() + arr2.size()`). Duplicate values across or
within arrays are counted separately.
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
Intuition : Use a similar technique to merge sort to merge the arrays and keep count
of how many elements have been merged. When the count reaches k, we find the k-th
element in the sorted combination of the two sorted arrays.

Time Complexity : O(N + M)
Specifically O(k) when 1 <= k <= N + M, where N = arr1.size() and M = arr2.size().

Aux. Space Req. : O(1)

Note : Requires both arrays to be sorted in ascending order and 1 <= k <= N + M. If
either array is empty, accessing `arr1[n1 - 1]` or `arr2[n2 - 1]` causes an
out-of-bounds read. If k is out of range (k < 1 or k > N + M), returns
`min(arr1[n1 - 1], arr2[n2 - 1])`.
*/
int kthElement1(vector<int> &arr1, vector<int> &arr2, int k)
{
    int n1 = arr1.size(), n2 = arr2.size();
    int n = n1 + n2;
    if (k == n)
        return (max(arr1[n1 - 1], arr2[n2 - 1]));
    int count = 0, i = 0, j = 0;

    while (i < n1 && j < n2)
    {
        if (arr1[i] < arr2[j])
        {
            count++;
            if (count == k)
            {
                return arr1[i];
            }
            i++;
        }
        else
        {
            count++;
            if (count == k)
            {
                return arr2[j];
            }
            j++;
        }
    }

    while (i < n1)
    {
        count++;
        if (count == k)
        {
            return arr1[i];
        }
        i++;
    }

    while (j < n2)
    {
        count++;
        if (count == k)
        {
            return arr2[j];
        }
        j++;
    }

    return min(arr1[n1 - 1], arr2[n2 - 1]);
}

/*
Algorithm Used : Binary Search on Partition
Intuition : Use binary search to split both arrays so that exactly k elements lie on
the left side. If the split is valid (l1 <= r2 and l2 <= r1), the answer is
max(l1, l2). Otherwise, adjust the split using binary search.

Time Complexity : O(log(min(N, M)))
Where N = arr1.size() and M = arr2.size().

Aux. Space Req. : O(1)
At most one recursive swap call when N > M.

Note : Requires both arrays to be sorted in ascending order and 1 <= k <= N + M
(returns INT_MIN if k == 0 and 0 if k > N + M). Handles one empty array safely as long
as 1 <= k <= N + M.
*/
int kthElement2(vector<int> &arr1, vector<int> &arr2, int k)
{
    int n1 = arr1.size(), n2 = arr2.size();
    if (n1 > n2)
    {
        return kthElement2(arr2, arr1, k);
    }

    int n = n1 + n2, low = max(0, k - n2), high = min(k, n1);
    int left = k;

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

            return max(l1, l2);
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

    int k = 10;
    int kthEle = kthElement2(arr1, arr2, k);
    cout << k << "th Element after sorted combination of Arr1 and Arr2 : " << kthEle;

    return 0;
}