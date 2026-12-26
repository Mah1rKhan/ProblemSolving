/*
Problem Description : Given an unsorted array of integers, find the length of the
longest sequence of consecutive integers (elements can appear anywhere in the array
in any order).

for ex.
arr = [102, 4, 100, 1, 101, 3, 2, 1, 1]

Length of longest consecutive sequence : 4

Note : Elements of the consecutive sequence do not need to be contiguous in the
array, and duplicates do not increase the sequence length (here [1, 2, 3, 4] has
length 4). All functions in this file assume the array is non-empty (they return 1
for an empty array).
*/
#include <iostream>
#include <unordered_set>
using namespace std;

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

bool linearSearch(int n, vector<int> &arr)
{
    for (int i = 0; i < arr.size(); i++)
    {
        if (arr[i] == n)
        {
            return true;
        }
    }
    return false;
}

/*
Algorithm Used : Brute Force (Nested Search using Linear Search)
Intuition : Check for all consecutive integer subsequences using linear search and
keep updating the maximum length.

Time Complexity : O(N^3)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Returns 1 instead of 0 when the input array is empty.
*/
int longestConsecutiveSequence1(vector<int> &arr)
{
    int longestLen = 1;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        vector<int> sequence;
        int a = arr[i];
        int currLen = 1;
        while (linearSearch(a + 1, arr) == true)
        {
            currLen++;
            a++;
        }
        if (currLen > longestLen)
        {
            longestLen = currLen;
        }
    }
    return longestLen;
}

/*
Algorithm Used : Sorting and Linear Scan
Intuition : Instead of counting the length of all consecutive integer subsequences,
sort the array first and then scan through it to count the length of consecutive
integers while updating the maximum length.

Time Complexity : O(N log N)
Where N is the size of the array.

Aux. Space Req. : O(log N)
For std::sort recursion stack.

Note : Modifies the input array in-place by sorting it. Returns 1 instead of 0 for
an empty array, and initializing lastEle to INT_MIN can miscount sequences starting
at INT_MIN.
*/
int longestConsecutiveSequence2(vector<int> &arr)
{
    int n = arr.size();
    int maxLen = 1;
    int currLen = 0, lastEle = INT_MIN;
    sort(arr.begin(), arr.end());
    for (int i = 0; i < n; i++)
    {
        if (lastEle == arr[i] - 1)
        {
            currLen++;
            lastEle = arr[i];
        }
        else if (arr[i] != lastEle)
        {
            currLen = 1;
            lastEle = arr[i];
        }
        maxLen = max(maxLen, currLen);
    }
    return maxLen;
}
/*
Algorithm Used : Hash Set (unordered_set)
Intuition : Use a hash set (unordered_set) for storing unique elements and finding
consecutive elements starting from numbers that have no predecessor.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the size of the
array.

Aux. Space Req. : O(N)
For storing unique elements in the unordered_set.

Note : Returns 1 instead of 0 when the input array is empty.
*/
int longestConsecutiveSequence3(vector<int> &arr)
{
    int n = arr.size();
    int maxLen = 1;
    int currLen = 0;
    unordered_set<int> s;
    for (int i = 0; i < n; i++)
    {
        s.insert(arr[i]);
    }
    for (auto a : s)
    {
        // If an element does not have predecessor , we check for consecutive subsequence from that
        // element only , otherwise the elements have already been iterated and subsequence length has
        // been found
        if (s.find(a - 1) == s.end())
        {
            currLen = 1;
            int x = a;

            // This loop is the find the length
            while (s.find(x + 1) != s.end())
            {
                x++;
                currLen++;
            }
        }
        maxLen = max(currLen, maxLen);
    }
    return maxLen;
}

int main()
{
    vector<int> arr = {102, 4, 100, 1, 101, 3, 2, 1, 1};
    display(arr);

    cout << longestConsecutiveSequence3(arr);

    return 0;
}