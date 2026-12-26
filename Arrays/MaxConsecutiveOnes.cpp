/*
Problem Description : Given an integer array, find the maximum number of consecutive
1s present in the array.

for ex.
arr = {1, 1, 0, 1, 1, 1}

Maximum consecutive 1s = 3

Note : Typically used with binary arrays (0s and 1s); any element not equal to 1
resets the current streak. Returns 0 for an empty array or when no 1s are present.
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
Algorithm Used : Linear Scan (Single Pass Counter)
Intuition : Traverse the array while counting consecutive 1s; whenever a non-1 element
is encountered, update the maximum streak so far and reset the counter to 0.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)
*/
int maxConsecutiveOnes(vector<int> &arr)
{
    int max = 0;
    int count = 0;
    for(int i=0; i<arr.size(); i++)
    {
        if(arr[i] == 1)
        {
            count++;
        }
        else
        {
            if(count > max)
            {
                max = count;
            }
            count = 0;
        }
    }
    if(count > max)
    {
        return count;
    }
    return max;
}

int main()
{
    vector<int> arr = {1,1,1,1,1};
    display(arr);


    cout << maxConsecutiveOnes(arr) << endl;
    return 0;
}