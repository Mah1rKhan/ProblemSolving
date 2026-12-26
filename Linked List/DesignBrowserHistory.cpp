/*
Problem Description : Design a browser history system starting from a given homepage
that supports visiting a new URL (clearing any forward history), moving a given number
of steps backward, moving a given number of steps forward, and retrieving the current
page.

for ex.
BrowserHistory("google.com")
visit("leetcode.com")    -> current page: "leetcode.com"
visit("youtube.com")     -> current page: "youtube.com"
back(1)                  -> returns "leetcode.com"
back(1)                  -> returns "google.com"
forward(1)               -> returns "leetcode.com"
visit("github.com")      -> clears "youtube.com", current page: "github.com"
forward(2)               -> returns "github.com"
back(5)                  -> returns "google.com"

Note : Uses a doubly linked list where currentPage is always valid (initialized with
homepage). Visiting a new URL deletes all forward pages ahead of currentPage. Moving
back or forward beyond available history stops at the homepage or most recent forward
page, respectively.
*/
#include <iostream>
#include <string>
#include <climits>
using namespace std;


// Implementation of a DLL
class ListNode
{
public:
    string data;
    ListNode *next;
    ListNode *back;

    ListNode(string x, ListNode *next = nullptr, ListNode *back = nullptr)
    {
        data = x;
        this->next = next;
        this->back = back;
    }
};


// Implementation of browser class
class BrowserHistory
{
private:
    ListNode *currentPage;

public:
    /*
    Algorithm Used : Doubly Linked List Initialization
    Intuition : Create a single ListNode storing the homepage URL and point
    currentPage to it as the starting history entry.

    Time Complexity : O(1)

    Aux. Space Req. : O(1)
    Allocates one ListNode for the homepage.
    */
    BrowserHistory(string homepage)
    {
        currentPage = new ListNode(homepage);
    }

    // Destructor
    /*
    Algorithm Used : Doubly Linked List Traversal and Deallocation
    Intuition : Walk backward using back pointers from currentPage to reach the
    homepage, then traverse forward from head to tail deleting every node in the list.

    Time Complexity : O(N)
    Where N is the total number of pages currently stored in history.

    Aux. Space Req. : O(1)

    Note : Assumes currentPage is non-null (guaranteed by constructor and operations).
    */
    ~BrowserHistory()
    {
        // Move to homepage
        while (currentPage->back)
            currentPage = currentPage->back;

        // Delete entire list
        while (currentPage)
        {
            ListNode *temp = currentPage;
            currentPage = currentPage->next;
            delete temp;
        }
    }

    /*
    Algorithm Used : Doubly Linked List Insertion with Forward History Truncation
    Intuition : Walk through and delete all forward nodes starting from
    currentPage->next, then allocate a new ListNode for url, link it after
    currentPage, and advance currentPage to the new node.

    Time Complexity : O(F)
    Where F is the number of forward pages deleted (O(N) worst case where N is total
    pages in history; O(1) amortized).

    Aux. Space Req. : O(1)
    Allocates one ListNode for the new URL.

    Note : Frees all nodes reachable from currentPage->next before appending url.
    */
    void visit(string url)
    {
        // Delete forward history
        ListNode *temp = currentPage->next;

        while (temp)
        {
            ListNode *nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }

        currentPage->next = nullptr;

        ListNode *newNode = new ListNode(url);
        newNode->back = currentPage;
        currentPage->next = newNode;
        currentPage = newNode;
    }

    /*
    Algorithm Used : Doubly Linked List Backward Traversal
    Intuition : Move currentPage backward step by step using the back pointer until
    steps reaches 0 or currentPage->back becomes nullptr, then return currentPage->data.

    Time Complexity : O(min(steps, B))
    Where B is the number of pages behind currentPage.

    Aux. Space Req. : O(1)

    Note : Stops at the homepage if steps exceeds available backward history; does
    nothing if steps <= 0.
    */
    string back(int steps)
    {
        while (steps > 0 && currentPage->back)
        {
            currentPage = currentPage->back;
            steps--;
        }

        return currentPage->data;
    }

    /*
    Algorithm Used : Doubly Linked List Forward Traversal
    Intuition : Move currentPage forward step by step using the next pointer until
    steps reaches 0 or currentPage->next becomes nullptr, then return currentPage->data.

    Time Complexity : O(min(steps, F))
    Where F is the number of forward pages ahead of currentPage.

    Aux. Space Req. : O(1)

    Note : Stops at the most recent forward page if steps exceeds available forward
    history; does nothing if steps <= 0.
    */
    string forward(int steps)
    {
        while (steps > 0 && currentPage->next)
        {
            currentPage = currentPage->next;
            steps--;
        }

        return currentPage->data;
    }

    /*
    Algorithm Used : Direct Pointer Access
    Intuition : Return the URL stored in currentPage->data directly.

    Time Complexity : O(1)

    Aux. Space Req. : O(1)
    */
    string getCurrentPage()
    {
        return currentPage->data;
    }

    void display()
    {
        cout << "\n==============================\n";
        cout << "Current Page : " << getCurrentPage() << endl;
        cout << "==============================\n";
    }
};

int main()
{
    string homepage = "google.com";
    BrowserHistory browser(homepage);

    int choice = 0;
    string url;

    while (choice != 5)
    {
        browser.display();

        cout << "1. Next Website\n";
        cout << "2. Previous Website\n";
        cout << "3. Visit New Website\n";
        cout << "4. Go to Homepage\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            browser.forward(1);
            break;

        case 2:
            browser.back(1);
            break;

        case 3:
            cout << "Enter website URL: ";
            cin >> url;
            browser.visit(url);
            break;

        case 4:
            browser.back(INT_MAX);
            break;

        case 5:
            cout << "Thanks for using the browser.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}