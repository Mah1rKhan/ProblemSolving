/*
Problem Description : Given an integer array, find and return all unique triplets
[a, b, c] from distinct indices whose sum is 0.

for ex.
arr = [-1, 0, 1, 2, -1, -4]

output :
-1 -1 2
-1 0 1

Note : Duplicate triplets are not allowed in the output, and the same array index
cannot be reused within a triplet. Negative numbers and duplicate values in the input
are supported. Returns an empty list if fewer than 3 elements exist or no valid triplet
sums to 0. Note that threeSum3 sorts the input array in-place.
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
}

/*
Algorithm Used : Brute Force (Three Nested Loops with Set Deduplication)
Intuition : Find every triplet, check if the sum is 0, and use a set for unique
triplets.

Time Complexity : O(N^3 * log K)
Where N is the size of arr and K is the number of unique zero-sum triplets (O(N^3)
triplet checks, with O(log K) std::set insertion per valid triplet).

Aux. Space Req. : O(K)
For the deduplication set (excluding the output list).

Note : Returns an empty list if arr.size() < 3. Sum arr[i] + arr[j] + arr[k] may
overflow 32-bit int for large values.
*/

vector<vector<int>> threeSum1(vector<int> &arr)
{
    set<vector<int>> s;
    int n = arr.size();
    for(int i=0; i<n; i++)
    {
        
        for(int j=i+1; j<n; j++)
        {   
            vector<int> subArr;
            for(int k=j+1; k<n; k++)
            {
                if((arr[i]+arr[j]+arr[k]) == 0)
                {
                    vector<int> temp = {arr[i],arr[j],arr[k]};
                    sort(temp.begin(), temp.end());
                    s.insert(temp);
                }
            }
        }
    }
    vector<vector<int>> result(s.begin(), s.end());
    // display(result);
    return result;
}

/*
Algorithm Used : Better (Hashing with Unordered Set and Set Deduplication)
Intuition : Find all pairs and check if the third element is present or not using a
hashset, and store sorted triplets in a set for uniqueness.

Time Complexity : O(N^2 * log K)
On average where N is the size of arr and K is the number of unique zero-sum triplets
(O(N^3) worst case due to hash collisions).

Aux. Space Req. : O(N + K)
For the hash set and deduplication set (excluding the output list).

Note : Returns an empty list if arr.size() < 3. Sum arr[i] + arr[j] may overflow
32-bit int for large values.
*/

vector<vector<int>> threeSum2(vector<int> &arr)
{
    set<vector<int>> s;
    int n = arr.size();
    for(int i=0; i<n; i++)
    {
        unordered_set<int> hashset;
        for(int j=i+1; j<n; j++)
        {
            int third = - (arr[i]+arr[j]);
            if(hashset.find(third) != hashset.end())
            {
                vector<int> temp = {arr[i],arr[j],third};
                sort(temp.begin(), temp.end());
                s.insert(temp);
            }
            hashset.insert(arr[j]);

        }
    }
    vector<vector<int>> result(s.begin(), s.end());
    return result;
}

/*
Algorithm Used : Optimal (Sorting + Two Pointers)
Intuition : Use a three-pointer approach on the sorted array, fixing one element and
moving the other two pointers inward based on the sum while skipping duplicates.

Time Complexity : O(N^2)
Where N is the size of arr (O(N log N) for sorting + O(N^2) for two-pointer scan).

Aux. Space Req. : O(log N)
For std::sort recursion stack (excluding the output list of K unique triplets).

Note : Modifies arr in-place by sorting it. Returns an empty list if arr.size() < 3.
Sum arr[i] + arr[j] + arr[k] may overflow 32-bit int for large values.
*/

vector<vector<int>> threeSum3(vector<int> &arr)
{
    int n = arr.size();
    sort(arr.begin(), arr.end());
    vector<vector<int>> result;
    for(int i=0; i<n; i++)
    {
        if(i > 0 && arr[i] == arr[i-1])
        {
            continue;
        }
        int j = i+1; 
        int k = n-1;
        while(j < k)
        {
            int sum = arr[i]+arr[j]+arr[k];
            if(sum < 0)
            {
                j++;
            }
            else if(sum > 0)
            {
                k--;
            }
            else
            {
                result.push_back({arr[i],arr[j],arr[k]});
                j++;
                k--;
                while(j < k && arr[j] == arr[j-1])  j++;
                while(j < k && arr[k] == arr[k+1])  k--;
            }
        }
    }
    return result;
}


int main()
{
    vector<int> arr = {-1,0,1,2,-1,-4};
    display(arr);

    cout << "\nTriplets : " << endl;
    vector<vector<int>> result = threeSum3(arr);
    display(result);

    

    return 0;
}