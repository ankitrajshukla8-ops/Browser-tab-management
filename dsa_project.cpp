#include <iostream>
#include <stack>
#include <string>
using namespace std;

// Doubly Linked List Node
struct Node {
    string url;
    Node* prev;
    Node* next;

    Node(string website) {
        url = website;
        prev = nullptr;
        next = nullptr;
    }
};

// Browser Management Class
class Browser {
private:
    Node* head;
    Node* current;

    stack<string> backStack;
    stack<string> forwardStack;

public:
    // Constructor
    Browser() {
        head = nullptr;
        current = nullptr;
    }

    // Open New Tab
    void openTab(string url) {
        Node* newNode = new Node(url);

        if (head == nullptr) {
            head = newNode;
            current = newNode;
        } else {
            Node* temp = head;

            while (temp->next != nullptr) {
                temp = temp->next;
            }

            temp->next = newNode;
            newNode->prev = temp;
            current = newNode;
        }

        cout << "New tab opened: " << url << endl;
    }

    // Close Current Tab
    void closeTab() {
        if (current == nullptr) {
            cout << "No tab available!\n";
            return;
        }

        Node* temp = current;

        if (current->prev != nullptr) {
            current->prev->next = current->next;
        } else {
            head = current->next;
        }

        if (current->next != nullptr) {
            current->next->prev = current->prev;
            current = current->next;
        } else {
            current = current->prev;
        }

        delete temp;
        backStack = stack<string>();
        forwardStack = stack<string>();

        cout << "Tab closed successfully!\n";
    }

    // Previous Tab
    void previousTab() {
        if (current != nullptr && current->prev != nullptr) {
            current = current->prev;
            backStack = stack<string>();
            forwardStack = stack<string>();
            cout << "Current tab: " << current->url << endl;
        } else {
            cout << "No previous tab!\n";
        }
    }

    // Next Tab
    void nextTab() {
        if (current != nullptr && current->next != nullptr) {
            current = current->next;
            backStack = stack<string>();
            forwardStack = stack<string>();
            cout << "Current tab: " << current->url << endl;
        } else {
            cout << "No next tab!\n";
        }
    }

    // Visit Website
    void visitWebsite(string url) {
        if (current == nullptr) {
            cout << "Open a tab first!\n";
            return;
        }

        backStack.push(current->url);

        while (!forwardStack.empty()) {
            forwardStack.pop();
        }

        current->url = url;

        cout << "Website visited: " << url << endl;
    }

    // Go Back
    void goBack() {
        if (current == nullptr || backStack.empty()) {
            cout << "No previous website!\n";
            return;
        }

        forwardStack.push(current->url);
        current->url = backStack.top();
        backStack.pop();

        cout << "Back to: " << current->url << endl;
    }

    // Go Forward
    void goForward() {
        if (current == nullptr || forwardStack.empty()) {
            cout << "No next website!\n";
            return;
        }

        backStack.push(current->url);
        current->url = forwardStack.top();
        forwardStack.pop();

        cout << "Forward to: " << current->url << endl;
    }

    // Display All Tabs
    void displayTabs() {
        if (head == nullptr) {
            cout << "No tabs open!\n";
            return;
        }

        Node* temp = head;

        cout << "\n----- OPEN BROWSER TABS -----\n";

        while (temp != nullptr) {
            cout << temp->url;

            if (temp == current) {
                cout << " <-- Current Tab";
            }

            cout << endl;
            temp = temp->next;
        }
    }

    // Display Current Tab
    void currentTab() {
        if (current == nullptr) {
            cout << "No current tab!\n";
        } else {
            cout << "Current Website: " << current->url << endl;
        }
    }

    // Destructor
    ~Browser() {
        Node* temp = head;

        while (temp != nullptr) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }
};

// Main Function
int main() {
    Browser browser;
    int choice;
    string url;

    do {
        cout << "\n===== BROWSER TAB MANAGEMENT SYSTEM =====\n";
        cout << "1. Open New Tab\n";
        cout << "2. Close Current Tab\n";
        cout << "3. Previous Tab\n";
        cout << "4. Next Tab\n";
        cout << "5. Visit Website\n";
        cout << "6. Go Back\n";
        cout << "7. Go Forward\n";
        cout << "8. Display All Tabs\n";
        cout << "9. Display Current Tab\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter website URL: ";
                cin >> url;
                browser.openTab(url);
                break;

            case 2:
                browser.closeTab();
                break;

            case 3:
                browser.previousTab();
                break;

            case 4:
                browser.nextTab();
                break;

            case 5:
                cout << "Enter website URL: ";
                cin >> url;
                browser.visitWebsite(url);
                break;

            case 6:
                browser.goBack();
                break;

            case 7:
                browser.goForward();
                break;

            case 8:
                browser.displayTabs();
                break;

            case 9:
                browser.currentTab();
                break;

            case 0:
                cout << "Browser closed successfully!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}