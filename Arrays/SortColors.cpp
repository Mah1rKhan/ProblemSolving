/*
Problem Description : Given an array containing only 0s, 1s, and 2s, sort the array
in-place in ascending order.

for ex.
arr = [1, 2, 1, 0, 2, 0, 1]

output = [0, 0, 1, 1, 1, 2, 2]

Note : Modifies the array in-place. Empty arrays are handled safely with no changes.
sortColors2 and sortColors3 assume the input only contains 0, 1, and 2 (any other
integer is treated as 2).
*/

#include<iostream>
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
Algorithm Used : Brute Force (Standard Library Sort / std::sort)
Intuition : Simply sort the array directly using the built-in std::sort function.

Time Complexity : O(N log N)
Where N is the size of arr.

Aux. Space Req. : O(log N)

Note : Modifies arr in-place; works for arbitrary integers, not just 0, 1, and 2.
*/

void sortColors1(vector<int> &arr)
{
    sort(arr.begin(), arr.end());
}


/*
Algorithm Used : Better (Counting Sort / Frequency Counting)
Intuition : Count the number of 0s, 1s, and 2s in a single pass, then overwrite the
array with that many 0s, 1s, and 2s in order.

Time Complexity : O(N)
Two passes over arr, where N is the size of arr.

Aux. Space Req. : O(1)

Note : Modifies arr in-place. Assumes arr contains only 0, 1, and 2 (any other value
is counted as 2).
*/
void sortColors2(vector<int> &arr)
{
    int count0 = 0, count1 = 0, count2 = 0;
    for(int i=0; i<arr.size(); i++)
    {
        if(arr[i] == 0)
        {
            count0++;
            continue;
        }
        else if(arr[i] == 1)
        {
            count1++;
            continue;
        }
        else
        {
            count2++;
        }
    }
    for(int i=0; i<count0; i++)
    {
        arr[i] = 0;
    }
    for(int i=count0; i<count0+count1; i++)
    {
        arr[i] = 1;
    }
    for(int i=count0+count1; i<count0+count1+count2; i++)
    {
        arr[i] = 2;
    }
}

/*
Algorithm Used : Optimal (Dutch National Flag Algorithm / Three Pointers)
Intuition : Use three pointers (low, mid, high) to partition the array into 0s before
low, 1s between low and mid, unknown elements between mid and high, and 2s after high;
swap arr[mid] to its partition until mid passes high.

Time Complexity : O(N)
Single pass, where N is the size of arr.

Aux. Space Req. : O(1)

Note : Modifies arr in-place. Assumes arr contains only 0, 1, and 2 (any other value
is treated as 2 and moved to the high partition).
*/
void sortColors3(vector<int> &arr)
{
    int low = 0, mid = 0, high = arr.size()-1;
    while(mid <= high)
    {
        if(arr[mid] == 0)
        {
            swap(arr[mid], arr[low]);
            mid++;
            low++;
        }
        
        else if(arr[mid] == 1)
        {
            mid++;
        }
        else
        {
            swap(arr[mid], arr[high]);
            high--;
        }

    }
}


int main()
{

    vector<int> arr = {1,2,1,0,2,0,1};
    display(arr);
    
    sortColors3(arr);
    display(arr);

    return 0;
}