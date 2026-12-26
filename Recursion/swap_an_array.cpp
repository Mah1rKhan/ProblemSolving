/*
Problem Description : Given an array of integers and its size, reverse the elements
of the array in-place using recursion.

for ex.
arr = [1, 2, 3, 4, 5], size = 5

5 4 3 2 1

Note : Modifies the input array in-place using 0-based indexing. Empty (size = 0) and
single-element (size = 1) arrays remain unchanged. Expects initial l = 0, r = size - 1
for swapArray1 and initial i = 0 (with size >= 0) for swapArray2; in main(), swapArray2
is called on the already-reversed array, restoring the original order.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Two-Pointer Recursion
Intuition : Use two pointers l (start) and r (end), swap arr[l] and arr[r], and
recursively move inward to l + 1 and r - 1 until l >= r.

Time Complexity : O(N)
Where N is size (performs floor(N / 2) swaps).

Aux. Space Req. : O(N)
For the recursion call stack (depth floor(N / 2) + 1).

Note : Modifies arr in-place. The size parameter is unused inside the function. Safely
handles empty (l = 0, r = -1) and single-element (l = 0, r = 0) arrays because the
base case checks l >= r.
*/
void swapArray1(int arr[], int size, int l , int r)
{
    if(l >= r) return;

    swap(arr[l],arr[r]);
    swapArray1(arr, size, l+1 , r-1);
}

/*
Algorithm Used : Single-Index Symmetric Recursion
Intuition : Use a single index i from the front, swap arr[i] with its symmetric
element arr[size - i - 1] from the back, and recurse with i + 1 until reaching the
midpoint (i == size / 2).

Time Complexity : O(N)
Where N is size (performs floor(N / 2) swaps).

Aux. Space Req. : O(N)
For the recursion call stack (depth floor(N / 2) + 1).

Note : Modifies arr in-place. Expects initial i = 0 (or 0 <= i <= size / 2) and
size >= 0; because the base case checks i == size / 2 instead of i >= size / 2, passing
i > size / 2 or negative size causes infinite recursion and out-of-bounds memory
access.
*/
void swapArray2(int arr[], int size , int i)
{
    if(i == size/2) return;
    swap(arr[i], arr[size-i-1]);

    swapArray2(arr,size,i+1);
}


int main()
{
    int arr[] = {1,2,3,4,5};
    int size = sizeof(arr)/sizeof(arr[0]);
    int left = 0;
    int right = size-1;

    swapArray1(arr,size,left,right);

    for(int i=0; i<size; i++)
    {
        cout << arr[i] << ' ';
    }
    cout << endl;

    swapArray2(arr,size,left);

    for(int i=0; i<size; i++)
    {
        cout << arr[i] << ' ';
    }    
    cout << endl;

}