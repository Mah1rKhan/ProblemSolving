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

void findSubsetSums(int index, vector<int> &arr, int sum, vector<int> &ans)
{
    // base condition
    if (index >= arr.size())
    {
        ans.push_back(sum);
        return;
    }

    // pick condtion
    findSubsetSums(index + 1, arr, sum + arr[index], ans);

    // not pick condition
    findSubsetSums(index + 1, arr, sum, ans);
}

vector<int> subsetSum(vector<int> &arr)
{
    vector<int> ans;
    int sum = 0;

    findSubsetSums(0, arr, sum, ans);

    sort(ans.begin(), ans.end());

    return ans;
}

int main()
{
    vector<int> arr = {1, 3, 2};
    cout << "Array : ";
    display(arr);

    vector<int> sums = subsetSum(arr);

    cout << "Subset sums : ";
    display(sums);

    return 0;
}