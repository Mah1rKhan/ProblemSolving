#include <iostream>
using namespace std;

void display(vector<int> &arr)
{
    if (arr.empty())
    {
        cout << "{}";
    }
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void display(vector<vector<int>> &arr)
{
    for (auto row : arr)
    {
        display(row);
    }
}

void generateSubsets(int index, vector<int> &arr, vector<int> &currSubset, vector<vector<int>> &ans)
{
    // Base condition
    ans.push_back(currSubset);

    for (int i = index; i < arr.size(); i++)
    {
        // skip duplicates
        if (i > index && arr[i] == arr[i - 1])
        {
            continue;
        }

        // pick current element
        currSubset.push_back(arr[i]);

        generateSubsets(i + 1, arr, currSubset, ans);

        // remove picked up element;

        currSubset.pop_back();
    }
}

vector<vector<int>> getUniqueSubsets(vector<int> &arr)
{
    sort(arr.begin(), arr.end());
    vector<vector<int>> ans;
    vector<int> currSubset;

    generateSubsets(0, arr, currSubset, ans);

    return ans;
}

int main()
{
    vector<int> arr = {1, 2, 3, 2};

    cout << "Array : ";
    display(arr);

    vector<vector<int>> uniqueSubsets = getUniqueSubsets(arr);
    cout << "Unique Subsets : " << endl;
    display(uniqueSubsets);

    return 0;
}