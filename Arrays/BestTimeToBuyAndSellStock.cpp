/*
Problem Description : Given an array of stock prices where prices[i] is the price on
day i, find the maximum profit you can achieve from a single buy-and-sell transaction.

for ex.
prices = [4, 5, 1, 6, 8, 3, 9, 7, 2]

Buy at price : 1, Sell at price : 9
Maximum Profit : 8

Note : You must buy on an earlier day before selling on a later day. If no profit can
be made (e.g., strictly decreasing prices), the maximum profit is 0. Both functions
assume the input array is non-empty.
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
Algorithm Used : Brute Force (Nested Loops)
Intuition : For every cost price, find the highest sell price to maximize the profit
using nested loops.

Time Complexity : O(N^2)
Where N is the size of arr.

Aux. Space Req. : O(1)

Note : Assumes arr is non-empty (accesses arr[0] directly). Prints the chosen buy and
sell prices to stdout as a side effect.
*/

int maxProfit1(vector<int> &arr)
{
    int maxProfit = 0;
    int ansBuy = arr[0];
    int ansSell = arr[0];
    int n = arr.size();
    for (int i = 0; i < n; i++)
    {
        int cost = arr[i];
        int currProfit = 0;

        for (int j = i + 1; j < n; j++)
        {
            int sell = arr[j];
            currProfit = sell - cost;
            if (currProfit > maxProfit)
            {
                maxProfit = currProfit;
                ansBuy = cost;
                ansSell = sell;
            }
        }
    }
    cout << "Buy at price : " << ansBuy << endl;
    cout << "Sell at price : " << ansSell << endl;
    return maxProfit;
}

/*
Algorithm Used : Single Pass (Running Minimum Tracking)
Intuition : Start from the left and keep updating the minimum price seen so far and
the maximum profit.

Time Complexity : O(N)
Where N is the size of arr.

Aux. Space Req. : O(1)

Note : Assumes arr is non-empty (accesses arr[0] directly). Prints the chosen buy and
sell prices to stdout as a side effect.
*/

int maxProfit2(vector<int> &arr)
{
    int maxProfit = 0;
    int ansBuy = arr[0], ansSell = arr[0];
    int n = arr.size();
    int mini = arr[0];
    for (int i = 1; i < n; i++)
    {
        int currProfit = arr[i] - mini;
        if (currProfit > maxProfit)
        {
            maxProfit = currProfit;
            ansBuy = mini;
            ansSell = arr[i];
        }
        mini = min(mini, arr[i]);
    }

    cout << "Buy at price : " << ansBuy << endl;
    cout << "Sell at price : " << ansSell << endl;
    return maxProfit;
}

int main()
{

    vector<int> arr = {4, 5, 1, 6, 8, 3, 9, 7, 2};
    cout << "Prices : ";
    display(arr);

    int maxProfit = maxProfit2(arr);
    cout << "Maximum Profit : " << maxProfit;
    return 0;
}