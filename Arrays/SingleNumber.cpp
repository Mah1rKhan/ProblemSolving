/*
Problem Description : Given an array of integers where every element appears twice
except for one element that appears only once, find and return that single element.

for ex.
arr = [1, 1, 2, 3, 4, 2, 4]

output = 3

Note : Negative numbers are supported. For singleNumber3 (XOR), every other element
must appear an even number of times (twice); on an empty array, singleNumber3 returns 0
while singleNumber1 and singleNumber2 return -1. Also, singleNumber1 and singleNumber2
return -1 when no unique element exists, which is indistinguishable from -1 being the
single element.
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
Algorithm Used : Brute Force (Nested Loops)
Intuition : For each element, scan the array with an inner loop to check if it appears
at any other index, and return the element that appears only once.

Time Complexity : O(N^2)
Where N is the size of arr.

Aux. Space Req. : O(1)

Note : Returns -1 if no element appears once (ambiguous if -1 is a valid input element
or if arr is empty).
*/

int singleNumber1(vector<int> &arr)
{
    for(int i=0; i<arr.size(); i++)
    {
        int count = 1;
        for(int j=0; j<arr.size(); j++)
        {
            if(arr[i] == arr[j] && j != i)
            {
                count++;
                break;
            }
        }
        if(count == 1)
        {
            return arr[i];
        }
    }
    return -1;
}

/*
Algorithm Used : Hash Map (Frequency Counting with Unordered Map)
Intuition : Traverse the array and store the frequency of each element in an unordered
map, then iterate through the map to return the element with frequency 1.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the size of arr.

Aux. Space Req. : O(N)

Note : Returns -1 if no element appears once (ambiguous if -1 is a valid input element
or if arr is empty).
*/

int singleNumber2(vector<int> &arr)
{
    int n = arr.size();
    unordered_map<int, int> freq;
    for(int i=0; i<n; i++)
    {
        if(freq.find(arr[i]) != freq.end())
        {
            freq[arr[i]]++;
        }
        else
        {
            freq.insert({arr[i], 1});
        }
    }

    for(auto x : freq)
    {
        if(x.second == 1)
        {
            return x.first;
        }
    }
    return -1;
}


/*
Algorithm Used : Optimal (Bitwise XOR)
Intuition : XOR all elements of the array together; since a ^ a = 0 and a ^ 0 = a,
every duplicate pair cancels out and only the single element remains.

Time Complexity : O(N)
Where N is the size of arr.

Aux. Space Req. : O(1)

Note : Requires every other element to appear an even number of times (twice) and
exactly one element to appear once; returns 0 if arr is empty or has no single
element.
*/
int singleNumber3(vector<int> &arr)
{
    int xor1 = 0;
    for(int i=0; i<arr.size(); i++)
    {
        xor1 = xor1^arr[i];
    }

    return xor1;

}

int main()
{

    vector<int> arr = {1,1,2,3,4,2,4};
    display(arr);

    cout << singleNumber3(arr) << endl;

    return 0;
}