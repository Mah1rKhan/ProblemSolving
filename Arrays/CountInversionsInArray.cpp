/*
Problem Description : Given an integer array, count the total number of inversions in
the array.
An inversion is a pair of indices (i, j) such that i < j and arr[i] > arr[j].

for ex.
arr = [5, 3, 2, 4, 1]

No. of Inversions : 8
(Pairs are (5,3), (5,2), (5,4), (5,1), (3,2), (3,1), (2,1), (4,1))

Note : Equal elements (arr[i] == arr[j]) do not count as an inversion. A sorted
(non-decreasing) array has 0 inversions, a strictly decreasing array of length N has
N*(N-1)/2 inversions, and arrays of size 0 or 1 have 0 inversions.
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
Intuition : Use nested loops to find all reverse pairs where arr[j] < arr[i] and
increase count as per the condition.

Time Complexity : O(N^2)
Where N is the size of arr.

Aux. Space Req. : O(1)

Note : Uses int for count, which can overflow for large arrays if the inversion count
exceeds INT_MAX.
*/

int countInversions1(vector<int> &arr)
{
    int count = 0;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[i])
            {
                count++;
            }
        }
    }

    return count;
}


int merge(vector<int> &arr, int low, int mid, int high);
int mS(vector<int> &arr, int low, int high);
int mergeSort(vector<int> &arr);

/*
Algorithm Used : Divide and Conquer (Merge Sort)
Intuition : Use the merge sort concept so both halves are sorted, and apply a
two-pointer approach while merging: when arr[left] > arr[right], add mid - left + 1
to count.

Time Complexity : O(N log N)
Where N is the size of arr.

Aux. Space Req. : O(N)
For the copied array, temporary merge vector, and O(log N) recursion stack.

Note : Copies arr before sorting so the original input array is not modified. Uses int
for count, which can overflow for large arrays if the inversion count exceeds INT_MAX.
*/
int countInversions2(vector<int> &arr)
{
    vector<int> copyArr(arr.begin(), arr.end());
    return mergeSort(copyArr);
}

int merge(vector<int> &arr, int low, int mid, int high)
{
    int count = 0;
    vector<int> temp;
    int left = low;
    int right = mid + 1;
    while (left <= mid && right <= high)
    {
        if (arr[left] <= arr[right])
        {
            temp.push_back(arr[left]);
            left++;
        }
        else
        {
            count += (mid-left+1);
            temp.push_back(arr[right]);
            right++;
        }
    }

    while (left <= mid)
    {
        temp.push_back(arr[left]);
        left++;
    }

    while (right <= high)
    {
        temp.push_back(arr[right]);
        right++;
    }

    for (int i = low; i <= high; i++)
    {
        arr[i] = temp[i - low];
    }
    return count;
}

int mS(vector<int> &arr, int low, int high)
{
    int count = 0;
    if (low >= high)
    {
        return count;
    }
    int mid = (low + high) / 2;
    count += mS(arr, low, mid);
    count += mS(arr, mid + 1, high);
    count += merge(arr, low, mid, high);
    return count;
}

int mergeSort(vector<int> &arr)
{
    int n = arr.size();
    return mS(arr, 0, n - 1);
}



int main()
{
    vector<int> arr = {5, 3, 2, 4, 1};
    display(arr);


    cout << "No. of Inversions : " <<countInversions2(arr) << endl;

    display(arr);

    return 0;
}