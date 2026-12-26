/*
Problem Description : Given an array of N integers, find and return all elements that
appear strictly more than N/3 times.

for ex.
arr = [4, 3, 4, 2, 4, 2, 4, 2, 5, 2]

Majority elements : [4, 2]

Note : Uses integer division for N/3 (e.g., for N = 10, N/3 = 3, so elements must
appear at least 4 times). At most two distinct elements can appear more than N/3
times. Returns an empty list if no such element exists or if the array is empty; the
brute-force implementation may produce duplicate entries in its output.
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
Intuition : Compare each element with all other elements to find the frequency, and
add it to the result if its count exceeds N/3.

Time Complexity : O(N^2)
Where N is the size of the array.

Aux. Space Req. : O(1)
Extra space (up to O(N) for the result vector due to missing deduplication).

Note : Does not check whether ele is already in result, so an element appearing >=
(N / 3) + 2 times is added multiple times to the output.
*/
vector<int> majorityElement2_1(vector<int> &arr)
{
    int n = arr.size();
    vector<int> result;
    for (int i = 0; i < n; i++)
    {
        int ele = arr[i];
        int count = 0;
        for (int j = i; j < n; j++)
        {
            if (ele == arr[j])
            {
                count++;
            }
        }
        if (count > n / 3)
        {
            result.push_back(ele);
        }
    }
    return result;
}

/*
Algorithm Used : Hash Map (unordered_map Frequency Counting)
Intuition : Use an unordered map to store every unique element and its frequency,
adding an element to the result as soon as its count reaches (N / 3) + 1.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the size of the
array.

Aux. Space Req. : O(N)
For the hash map (output vector holds at most 2 elements).

Note : Adds each qualifying element once when its count reaches (N / 3) + 1 and
stops early once 2 majority elements are found.
*/
vector<int> majorityElement2_2(vector<int> &arr)
{
    int n = arr.size(), min = (n / 3) + 1;
    vector<int> result;
    unordered_map<int, int> mpp;
    for (int i = 0; i < n; i++)
    {
        mpp[arr[i]]++;
        if (mpp[arr[i]] == min)
        {
            result.push_back(arr[i]);
        }

        if (result.size() == 2)
        {
            break;
        }
    }
    return result;
}

/*
Algorithm Used : Extended Boyer-Moore Voting Algorithm
Intuition : Use the extended voting algorithm by tracking two candidate elements and
their counts in a first pass, then verify their actual frequencies in a second pass.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)
Extra space (output vector holds at most 2 elements).

Note : Uses INT_MIN as the initial sentinel for both candidates; if the array
contains INT_MIN while ele2 remains INT_MIN, INT_MIN can be counted and pushed twice
into the result.
*/
vector<int> majorityElement2_3(vector<int> &arr)
{
    int count1 = 0, count2 = 0, ele1 = INT_MIN, ele2 = INT_MIN;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        if (count1 == 0 && arr[i] != ele2)
        {
            count1 = 1;
            ele1 = arr[i];
        }
        else if (count2 == 0 && arr[i] != ele1)
        {
            count2 = 1;
            ele2 = arr[i];
        }
        else if (arr[i] == ele1)
        {
            count1++;
        }
        else if (arr[i] == ele2)
        {
            count2++;
        }
        else
        {
            count1--;
            count2--;
        }
    }
    count1 = 0, count2 = 0;
    vector<int> result;
    int mini = (n / 3) + 1;
    for (int i = 0; i < n; i++)
    {
        if (arr[i] == ele1)
        {
            count1++;
        }
        if (arr[i] == ele2)
        {
            count2++;
        }
    }
    if (count1 >= mini)
    {
        result.push_back(ele1);
    }
    if (count2 >= mini)
    {
        result.push_back(ele2);
    }
    return result;
}

int main()
{
    vector<int> arr = {4, 3, 4, 2, 4, 2, 4, 2, 5, 2};
    cout << "Array : ";
    display(arr);

    vector<int> majorityElements = majorityElement2_3(arr);
    cout << "Majority elements : ";
    display(majorityElements);

    return 0;
}