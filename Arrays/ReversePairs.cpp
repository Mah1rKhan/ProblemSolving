/*
Problem Description : Given an integer array, count the total number of reverse pairs
in the array. A reverse pair is a pair of indices (i, j) such that i < j and
arr[i] > 2 * arr[j].

for ex.
arr = {40, 25, 19, 12, 9, 6, 2}

Output :
15

Note : Uses 0-based indexing with strictly i < j. Works with negative numbers, zero,
and duplicate values. Large values require 64-bit multiplication for 2 * arr[j] to
prevent 32-bit integer overflow.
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
Intuition : Use nested loops to find all the reverse pairs and increase count as per
the condition (arr[i] > 2 * arr[j]).

Time Complexity : O(N^2)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Casts elements to long long before doubling, avoiding 32-bit integer overflow.
*/
int reversePairs1(vector<int> &arr)
{
    int count = 0;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        long long ele1 = arr[i];

        for (int j = i + 1; j < n; j++)
        {
            long long ele2 = arr[j];
            ele2 = 2 * ele2;

            if (ele1 > ele2)
            {
                count++;
            }
        }
    }

    return count;
}

int countPairs(vector<int> &arr, int low, int mid, int high);
void merge(vector<int> &arr, int low, int mid, int high);
int mS(vector<int> &arr, int low, int high);
int mergeSort(vector<int> &arr);



/*
Algorithm Used : Modified Merge Sort (Divide and Conquer with Two Pointers)
Intuition : Use the merge sort concept and count all the reverse pairs across the
divided sorted halves before merging using a two-pointer approach.

Time Complexity : O(N log N)
Where N is the size of the array.

Aux. Space Req. : O(N)
For the copy of the input array, temporary merge vector, and O(log N) recursion stack.

Note : Copies the input array so the original array is not modified. The helper
countPairs computes 2 * arr[right] using 32-bit int arithmetic, which risks integer
overflow when arr[right] > INT_MAX / 2 or < INT_MIN / 2 (and prints each reverse pair
found).
*/
int reversePairs2(vector<int> &arr)
{
    vector<int> copyArr(arr.begin(), arr.end());
    int n = arr.size();
    return mergeSort(copyArr);
}

void merge(vector<int> &arr, int low, int mid, int high)
{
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
}

int countPairs(vector<int> &arr, int low, int mid, int high)
{
    int count = 0;
    int right = mid + 1;

    for (int i = low; i <= mid; i++)
    {
        while (right <= high && arr[i] > 2 * arr[right])
        {
            cout << arr[i] << ',' << arr[right] << endl;
            right++;
        }
        count += (right - (mid + 1));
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
    count += countPairs(arr, low, mid, high);
    merge(arr, low, mid, high);

    return count;
}

int mergeSort(vector<int> &arr)
{
    int n = arr.size();

    return mS(arr, 0, n - 1);
}

int main()
{

    vector<int> arr = {40, 25, 19, 12, 9, 6, 2};
    display(arr);

    int reversePairs = reversePairs2(arr);

    cout << "No. of Reverse Pairs : " << reversePairs << endl;

    display(arr);

    return 0;
}