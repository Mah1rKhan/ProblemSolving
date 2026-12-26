/*
Problem Description : Given an array of N integers, find and return the majority
element (the element that appears strictly more than N/2 times).

for ex.
arr = [4, 2, 4, 3, 4, 5, 4]

Majority element : 4

Note : Uses integer division for N/2 (e.g., for N = 7, N/2 = 3, so an element must
appear at least 4 times). Moore's Voting Algorithm assumes the array is non-empty and
a majority element always exists; the brute-force and hash-map solutions return -1 if
no majority element is found.
*/

#include <iostream>
#include <unordered_map>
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
Intuition : Check how many times a single element is repeated using nested loops; if
its count exceeds N/2, return it.

Time Complexity : O(N^2)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Returns -1 if no element occurs more than N/2 times (so -1 as a valid
majority element is indistinguishable from not found).
*/
int majorityElement1(vector<int> &arr)
{
    int n = arr.size();
    for (int i = 0; i < n; i++)
    {
        int count = 1;
        for (int j = i + 1; j < n; j++)
        {
            if (arr[i] == arr[j])
            {
                count++;
            }
        }
        if (count > n / 2)
        {
            return arr[i];
        }
    }
    return -1;
}

/*
Algorithm Used : Hash Map (unordered_map Frequency Counting)
Intuition : Store each element and its frequency in an unordered map, and return the
element once its frequency exceeds N/2.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the size of the
array.

Aux. Space Req. : O(N)
For storing element frequencies in the hash map.

Note : Fails when N = 1 (returns -1 because the > N/2 check is only performed on
subsequent occurrences, not on initial insertion), and returns -1 if no majority
element exists.
*/
int majorityElement2(vector<int> &arr)
{
    int n = arr.size();
    unordered_map<int, int> mpp;
    for (int i = 0; i < n; i++)
    {
        if (mpp.find(arr[i]) != mpp.end())
        {
            mpp[arr[i]]++;
            if (mpp[arr[i]] > n / 2)
            {
                return arr[i];
            }
        }
        else
        {
            mpp.insert({arr[i], 1});
        }
    }
    return -1;
}

/*
Algorithm Used : Moore's Voting Algorithm
Intuition : Any vote not in our favour is a vote against us. Track a candidate
element, incrementing its count on matches and decrementing on mismatches, and pick a
new candidate whenever the count becomes 0.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Assumes the array is non-empty (N >= 1) and a majority element (> N/2
occurrences) is guaranteed to exist. Skips the verification pass, so it returns an
arbitrary candidate if none exists and leaves ele uninitialized if the array is empty.
*/
int majorityElement3(vector<int> &arr)
{
    int n = arr.size();
    int ele;
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        if (count == 0)
        {
            ele = arr[i];
            // cout << ele << endl;
            count++;
        }
        else if (arr[i] == ele)
        {
            count++;
        }
        else
        {
            count--;
        }
    }
    return ele;
}

int main()
{
    vector<int> arr = {4, 2, 4, 3, 4, 5, 4};

    cout << "Array : ";
    display(arr);

    cout << "Majority element is : ";
    cout << majorityElement3(arr) << endl;

    return 0;
}