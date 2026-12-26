/*
Problem Description : Given an integer array and a target integer, find all unique
quadruplets [a, b, c, d] from different indices in the array such that
a + b + c + d == target.

for ex.
arr = [10, 2, 3, 4, 5, 7, 8], target = 23

Quadruplets :
[2, 3, 8, 10]
[2, 4, 7, 10]
[3, 5, 7, 8]

Note : Each quadruplet must use four distinct indices, though duplicate array values
at different indices may be used. Duplicate quadruplets (same four values) are
excluded from the result. Returns an empty list if arr has fewer than 4 elements or
no valid quadruplet exists.
*/

#include <iostream>
#include <set>
#include <unordered_set>
using namespace std;

void display(vector<int> &arr)
{
    for(auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void display(vector<vector<int>> &arr)
{
    for(auto row : arr)
    {
        for(auto x : row)
        {
            cout << x << ' ';
        }
        cout << endl;
    }
    cout << endl;
}
/*
Algorithm Used : Brute Force (Four Nested Loops with Set Deduplication)
Intuition : Use four nested loops to find all quadruplets summing to target, sort
them, and store them in a set to keep only unique ones.

Time Complexity : O(N^4 * log U)
Worst case (O(N^4) ignoring set log factor), where N is the size of arr and U is
the number of unique valid quadruplets.

Aux. Space Req. : O(U)
For the deduplication set and output vector, where U is the number of unique valid
quadruplets.
*/

vector<vector<int>> fourSum1(vector<int> &arr, int target)
{
    set<vector<int>> s;
    int n = arr.size();

    for(int i=0; i<n; i++)
    {
        for(int j=i+1; j<n; j++)
        {
            for(int k=j+1; k<n; k++)
            {
                for(int l=k+1; l<n; l++)
                {
                    long long sum = arr[i];
                    sum += arr[j];
                    sum += arr[k];
                    sum += arr[l];

                    if(sum == target)
                    {
                        vector<int> temp = {arr[i],arr[j],arr[k],arr[l]};
                        sort(temp.begin(), temp.end());
                        s.insert(temp);
                    }
                }
            }
        }
    }
    vector<vector<int>> result(s.begin(), s.end());
    return result;
}

/*
Algorithm Used : Three Nested Loops with Hash Set (unordered_set) and Set Deduplication
Intuition : Use nested loops for the first two elements and an unordered_set to find
the fourth element, then sort and store valid quadruplets in a set for uniqueness.

Time Complexity : O(N^3 * log U)
Average case (O(N^4) worst case due to unordered_set collisions), where N is the
size of arr and U is the number of unique valid quadruplets.

Aux. Space Req. : O(N + U)
Where N is the size of arr (for unordered_set) and U is the number of unique valid
quadruplets (for deduplication set and output).
*/

vector<vector<int>> fourSum2(vector<int> &arr, int target)
{
    int n = arr.size();
    set<vector<int>> s;

    for(int i=0; i<n; i++)
    {
        for(int j=i+1; j<n; j++)
        {
            unordered_set<long long> st;
            for(int k=j+1; k<n; k++)
            {
                long long sum = arr[i];
                sum += arr[j];
                sum += arr[k];
                long long fourth = target - sum;
                if(st.find(fourth) != st.end())
                {
                    vector<int> temp = {arr[i],arr[j],arr[k],(int)fourth};
                    sort(temp.begin(), temp.end());
                    s.insert(temp);
                }
                st.insert(arr[k]);
            }
        }
    }

    vector<vector<int>> result(s.begin(), s.end());
    return result;
}

/*
Algorithm Used : Sorting + Two Pointers
Intuition : Sort the array, fix the first two elements while skipping duplicates, and
use the two-pointer approach on the remaining sorted array to find valid pairs.

Time Complexity : O(N^3)
Where N is the size of arr (O(N log N) sorting + O(N^3) search).

Aux. Space Req. : O(log N)
For std::sort excluding the output vector (O(log N + U) including result, where U
is the number of unique valid quadruplets).

Note : Sorts and modifies the input array arr in-place.
*/


vector<vector<int>> fourSum3(vector<int> &arr, int target)
{
    int n = arr.size();
    sort(arr.begin(), arr.end());
    vector<vector<int>> result;
    for(int i=0; i<n; i++)
    {
        if(i > 0 && arr[i] == arr[i-1]) continue;

        for(int j=i+1; j<n; j++)
        {
            if(j != i+1 && arr[j] == arr[j-1])  continue;
            int k = j+1;
            int l = n-1;

            while(k < l)
            {
                long long sum = arr[i];
                sum += arr[j];
                sum += arr[k];
                sum += arr[l];
                if(sum == target)
                {
                    vector<int> temp = {arr[i],arr[j],arr[k],arr[l]};
                    result.push_back(temp);
                    k++;
                    l--;
                    while(k < l && arr[k] == arr[k-1])  k++;
                    while(k < l && arr[l] == arr[l+1])  l--;
                }
                else if(sum < target)
                {
                    k++;
                }
                else
                {
                    l--;
                }
            }

        }
    }
    return result;
}

int main()
{

    vector<int> arr = {10,2,3,4,5,7,8};
    display(arr);
    cout << "\n" << arr.size();
    cout << endl;
    
    int target = 23;

    vector<vector<int>> quads = fourSum3(arr, target);
    display(quads);

    return 0;
}