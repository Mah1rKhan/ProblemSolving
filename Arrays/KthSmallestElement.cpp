/*
Problem Description : Given an array of integers and an integer k (1-indexed), find
the k-th smallest distinct element in the array.

for ex.
arr = [7, 2, 1, 4, 2, 4], k = 3

3rd smallest distinct element : 4

Note : Uses 1-based indexing for k and ignores duplicate values when counting distinct
elements. Sorts the input array in-place and prints the sorted array and its size.
Assumes a non-empty array (N >= 1) and 1 <= k <= number of distinct elements; if
k <= 0 or k exceeds the distinct count, the largest element is returned.
*/
#include <iostream>
using namespace std;

void display(vector<int> &arr)
{
    for(auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Sorting and Linear Scan
Intuition : Sort the array in non-decreasing order, then scan through adjacent
elements and increment a distinct count whenever the value changes until the k-th
distinct element is reached.

Time Complexity : O(N log N)
Where N is the size of the array.

Aux. Space Req. : O(log N)
For std::sort recursion stack.

Note : Modifies the input array in-place by sorting it (and prints the sorted array
and N to stdout). Accesses arr[n - 1] unconditionally, so it fails with
out-of-bounds access on an empty array; returns the maximum element if k <= 0 or k
exceeds the number of distinct elements.
*/
int KthSmallestElement(vector<int> &arr, int k)
{
    sort(arr.begin(),arr.end());
    display(arr);
    int n = arr.size();
    cout << n << endl;
    vector<int> subArr;
    int count = 0;
    for(int i=0; i<n-1; i++)
    {
        if(arr[i] != arr[i+1])
        {
            count++;
        }
        if(count == k)
        {
            return arr[i];
        }
    }
    return arr[n-1];

}

int main()
{
    vector<int> arr = {3,2,1,4,2,4,5,6,8,7,9};
    display(arr);

    int result = KthSmallestElement(arr, 9);
    cout << result;


    return 0;
}