/*
Problem Description : Given an integer array and an integer k, find the total number
of contiguous subarrays whose bitwise XOR of all elements equals k.

for ex.
arr = [4, 2, 2, 6, 4], k = 6

Count : 4 (subarrays are [4, 2], [4, 2, 2, 6, 4], [2, 2, 6], [6])

Note : A subarray is contiguous and single-element subarrays are included. Empty
subarrays are not counted (an empty input array returns 0). See the Note on
subarrayXOR3 regarding k = 0.
*/
#include <iostream>
#include <bitset>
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
Algorithm Used : Brute Force (Three Nested Loops)
Intuition : Generate all subarrays using nested loops, compute the bitwise XOR of each
subarray, and increment count whenever the XOR equals k.

Time Complexity : O(N^3)
Where N is the size of arr.

Aux. Space Req. : O(1)
*/
int subarrayXOR1(vector<int> &arr, int k)
{
    int count = 0;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            int XOR = 0;
            // vector<int> subArr;
            for (int s = i; s <= j; s++)
            {
                // subArr.push_back(arr[s]);
                XOR = XOR ^ arr[s];
            }
            if (XOR == k)
            {
                // display(subArr);
                count++;
            }
        }
    }
    return count;
}

/*
Algorithm Used : Brute Force / Running Subarray XOR (Nested Loops)
Intuition : For each starting index, keep XORing each element into a running XOR and
increment count whenever the running XOR equals k.

Time Complexity : O(N^2)
Where N is the size of arr.

Aux. Space Req. : O(1)
*/
int subarrayXOR2(vector<int> &arr, int k)
{
    int n = arr.size();
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        int XOR = 0;
        for (int j = i; j < n; j++)
        {
            XOR = XOR ^ arr[j];
            if (XOR == k)
            {
                count++;
            }
        }
    }

    return count;
}


/*
Algorithm Used : Prefix XOR with Hash Map (unordered_map)
Intuition : Maintain a running prefix XOR and store prefix XOR frequencies in a hash
map. For each element, look up x = XOR ^ k in the map and add its frequency to count.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the size of arr.

Aux. Space Req. : O(N)
For storing prefix XOR frequencies in the unordered_map.

Note : Fails when k == 0 because mpp[XOR]++ is executed before looking up x = XOR ^ k;
when k == 0, x equals XOR, so every element falsely counts itself as a match. Works
correctly when k != 0.
*/
int subarrayXOR3(vector<int> &arr, int k)
{
    int n = arr.size();
    int count = 0;

    unordered_map<int, int> mpp;
    mpp[0] = 1;
    int XOR = 0;
    for(int i=0; i<n; i++)
    {
        XOR = XOR^arr[i];
        mpp[XOR]++;

        int x = XOR^k;

        if(mpp.find(x) != mpp.end())
        {
            count += mpp[x];
        }
    }
    

    return count;
}

int main()
{
    vector<int> arr = {4, 2, 2, 6, 4};
    display(arr);

    int k = 6;

    int count = subarrayXOR3(arr, k);
    cout << "Count : " << count;

    return 0;
}