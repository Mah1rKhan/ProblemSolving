/*
Problem Description : Given an integer array, find the contiguous subarray that has
the largest product and return that product.

for ex.
arr = {2, 3, -2, 4}

Maximum Product = 6

Note : A subarray is a contiguous part of the array, and a single element counts as a
subarray whose product is the element itself. Elements may be positive, negative, or
zero; intermediate products use 32-bit int (so large products may overflow), and an
empty array is not supported.
*/

#include <iostream>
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
Intuition : Try all possible subarray combinations and check each product to find the
maximum.

Time Complexity : O(N^3)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Returns INT_MIN for an empty array; uses 32-bit int for products, which may
overflow on large inputs.
*/

int maxProduct1(vector<int> &arr)
{
    int maxProduct = INT_MIN;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            int currProduct = 1;
            for (int k = i; k <= j; k++)
            {
                currProduct *= arr[k];
            }

            if (currProduct > maxProduct)
            {
                maxProduct = currProduct;
            }
        }
    }

    return maxProduct;
}

/*
Algorithm Used : Better Approach (Two Nested Loops / Running Product)
Intuition : Same as brute force, but maintain a running product instead of
re-iterating over each subarray to compute its product.

Time Complexity : O(N^2)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Accesses arr[0] directly (unsafe for an empty array) and only updates
maxProduct inside the inner loop (j = i + 1), so single-element subarrays for i > 0
are not compared against maxProduct; uses 32-bit int, which may overflow.
*/

int maxProduct2(vector<int> &arr)
{
    int maxProduct = arr[0];
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        int currProduct = arr[i];
        for (int j = i + 1; j < n; j++)
        {
            currProduct *= arr[j];

            if (currProduct > maxProduct)
            {
                maxProduct = currProduct;
            }
        }
    }
    return maxProduct;
}

/*
Algorithm Used : Optimal (Prefix and Suffix Product Scan)
Intuition : Use a two-pointer product approach (prefix from the start and suffix from
the end); in case of zero, reset the prefix or suffix product to 1.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Resets prefix or suffix to 1 upon encountering 0; returns INT_MIN for an empty
array and uses 32-bit int, which may overflow on large inputs.
*/

int maxProduct3(vector<int> &arr)
{
    int maxProduct = INT_MIN;
    int n = arr.size();
    int prefix = 1;
    int suffix = 1;

    for (int i = 0; i < n; i++)
    {
        if (prefix == 0)
        {
            prefix = 1;
        }
        if (suffix == 0)
        {
            suffix = 1;
        }

        prefix *= arr[i];
        suffix *= arr[n - i - 1];

        if (prefix > maxProduct || suffix > maxProduct)
        {
            maxProduct = max(maxProduct, max(prefix, suffix));
        }
    }

    return maxProduct;
}

int main()
{
    vector<int> arr = {2, 3, -2, 4};

    display(arr);

    int maxProduct = maxProduct3(arr);
    cout << "Maximum Product : " << maxProduct;

    return 0;
}