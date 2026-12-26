/*
Problem Description : Given an array of integers and a target value x, find the
0-based index of the first occurrence of x in the array, or return -1 if x is not
present.

for ex.
arr = [1, 4, 2, 3, 4, 5], x = 4

First occurrence index : 1

Note : Uses 0-based indexing. If x occurs multiple times, the index of its first
occurrence is returned. Works on unsorted arrays and returns -1 when x is absent or
the array is empty.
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
Algorithm Used : Linear Search
Intuition : Traverse the array from left to right and return the index of the first
element equal to x, or return -1 if the end of the array is reached.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)
*/
int linearSearch(vector<int> &arr, int x)
{
    for(int i=0; i<arr.size(); i++)
    {
        if(arr[i] == x)
        {
            return i;
        }
    }

    return -1;
}

int main()
{

    vector<int> arr = {1,4,2,3,4,5};
    display(arr);
    int x = 6;
    if(linearSearch(arr, x) >= 0)
    {
        cout << "First occurence of " << x << " is at Index " << linearSearch(arr, x) << endl;
    }
    else
    {
        cout << "Element " << x << " not found in the array" << endl;
    }

    return 0;
}
