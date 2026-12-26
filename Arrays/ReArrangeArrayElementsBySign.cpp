/*
Problem Description : Given an array of even size containing an equal number of
positive and negative integers, rearrange the elements so that positive and negative
elements alternate (starting with a positive element at index 0) while preserving their
relative order.

for ex.
arr = {-1, 2, 3, -4, 5, -6, -7, 8}

Output :
{2, -1, 3, -4, 5, -6, 8, -7}

Note : Assumes an even-sized array (size >= 2) with equal counts of positive (> 0)
and negative elements. Elements equal to 0 are treated as negative/non-positive.
Preserves the relative order among positives and among negatives.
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
Algorithm Used : Separate Positive and Negative Arrays (Brute Force)
Intuition : Use two separate containers to store positive and negative elements in
order, then reassign the elements in alternating order.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(N)

Note : Modifies the input array in-place and returns it. Assumes an even-sized array
with equal counts of positive (> 0) and negative (< 0) elements; unequal counts cause
out-of-bounds access, and 0 is grouped with negatives.
*/
vector<int> reArrangeArray1(vector<int> &arr)
{
    vector<int> positives;
    vector<int> negatives;
    int s = arr.size();
    for (int i = 0; i < s; i++)
    {
        if (arr[i] > 0)
        {
            positives.push_back(arr[i]);
        }
        else
        {
            negatives.push_back(arr[i]);
        }
    }

    int p = 0, n = 0;
    for (int i = 0; i < s; i += 2)
    {
        arr[i] = positives[p];
        p++;
        arr[i + 1] = negatives[n];
        n++;
    }
    return arr;
}

/*
Algorithm Used : Two Pointers (Alternating Even/Odd Index Placement)
Intuition : Use a two-pointer approach to assign the alternating elements in a new
container.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(N)
For the returned result vector.

Note : Does not modify the input array. Assumes an even-sized array with equal counts
of positive (> 0) and negative (< 0) elements; unequal counts cause out-of-bounds
writes, and 0 is placed at odd (negative) indices.
*/
vector<int> reArrangeArray2(vector<int> &arr)
{
    int n = arr.size();
    int countP = 0, countN = 1;

    vector<int> result(n, 0);
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > 0)
        {
            result[countP] = arr[i];
            countP += 2;
        }
        else
        {
            result[countN] = arr[i];
            countN += 2;
        }
    }
    return result;
}

int main()
{
    vector<int> arr = {-1, 2, 3, -4, 5, -6, -7, 8};
    cout << "Original array : ";
    display(arr);

    vector<int> result = reArrangeArray1(arr);
    cout << "Array after re-arranging : ";
    display(result);
}