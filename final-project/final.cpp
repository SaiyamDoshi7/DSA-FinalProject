#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
using namespace std;

// ========================= Linked List =========================
class Node {
public:
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class LinkedList {
    Node* head;
public:
    LinkedList() : head(nullptr) {}

    void createFromVector(const vector<int>& arr) {
        clear();
        for (int val : arr) insertAtTail(val);
    }

    void insertAtHead(int val) {
        Node* n = new Node(val);
        n->next = head;
        head = n;
    }

    void insertAtTail(int val) {
        Node* n = new Node(val);
        if (!head) { head = n; return; }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = n;
    }

    void insertAtPosition(int val, int pos) {
        if (pos <= 0 || !head) { insertAtHead(val); return; }
        Node* cur = head;
        for (int i = 0; cur->next && i < pos-1; i++) cur = cur->next;
        Node* n = new Node(val);
        n->next = cur->next;
        cur->next = n;
    }

    bool deleteValue(int val) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur) {
            if (cur->data == val) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                delete cur;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    int search(int val) {
        Node* cur = head;
        int idx = 0;
        while (cur) {
            if (cur->data == val) return idx;
            cur = cur->next;
            idx++;
        }
        return -1;
    }

    void reverse() {
        Node* prev = nullptr;
        Node* cur = head;
        while (cur) {
            Node* nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        head = prev;
    }

    void display() {
        if (!head) { cout << "Linked List is empty.\n"; return; }
        Node* cur = head;
        while (cur) {
            cout << cur->data;
            if (cur->next) cout << " -> ";
            cur = cur->next;
        }
        cout << "\n";
    }

    void clear() {
        Node* cur = head;
        while (cur) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        head = nullptr;
    }

    ~LinkedList() { clear(); }
};

// ========================= Sorting =========================
vector<int> mergeSort(const vector<int>& arr) {
    if (arr.size() <= 1) return arr;
    int mid = arr.size()/2;
    vector<int> left(arr.begin(), arr.begin()+mid);
    vector<int> right(arr.begin()+mid, arr.end());
    left = mergeSort(left);
    right = mergeSort(right);

    vector<int> merged;
    int i=0, j=0;
    while (i < left.size() && j < right.size()) {
        if (left[i] <= right[j]) merged.push_back(left[i++]);
        else merged.push_back(right[j++]);
    }
    while (i < left.size()) merged.push_back(left[i++]);
    while (j < right.size()) merged.push_back(right[j++]);
    return merged;
}

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            swap(arr[i], arr[j]);
            i++;
        }
    }
    swap(arr[i], arr[high]);
    return i;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi-1);
        quickSort(arr, pi+1, high);
    }
}

// ========================= Binary Search =========================
int binarySearch(const vector<int>& arr, int target) {
    int low = 0, high = arr.size()-1;
    while (low <= high) {
        int mid = (low+high)/2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) low = mid+1;
        else high = mid-1;
    }
    return -1;
}

// ========================= Menus =========================
vector<int> parseInputArray(const string& input) {
    vector<int> arr;
    stringstream ss(input);
    string temp;
    while (getline(ss, temp, ',')) {
        if (!temp.empty()) arr.push_back(stoi(temp));
    }
    return arr;
}

void linkedListMenu(LinkedList& ll) {
    while (true) {
        cout << "\n--- Linked List Menu ---\n";
        cout << "1. Create from array\n2. Insert at head\n3. Insert at tail\n4. Insert at position\n";
        cout << "5. Delete value\n6. Search value\n7. Reverse list\n8. Display list\n9. Back\n";
        cout << "Choose: ";
        int ch; cin >> ch;
        if (ch == 1) {
            cin.ignore();
            cout << "Enter integers (comma-separated): ";
            string line; getline(cin, line);
            ll.createFromVector(parseInputArray(line));
        } else if (ch == 2) {
            int v; cout << "Value: "; cin >> v; ll.insertAtHead(v);
        } else if (ch == 3) {
            int v; cout << "Value: "; cin >> v; ll.insertAtTail(v);
        } else if (ch == 4) {
            int v, p; cout << "Value: "; cin >> v; cout << "Position: "; cin >> p;
            ll.insertAtPosition(v, p);
        } else if (ch == 5) {
            int v; cout << "Value: "; cin >> v;
            cout << (ll.deleteValue(v) ? "Deleted\n" : "Not found\n");
        } else if (ch == 6) {
            int v; cout << "Value: "; cin >> v;
            int idx = ll.search(v);
            if (idx >= 0) cout << "Found at index " << idx << "\n";
            else cout << "Not found\n";
        } else if (ch == 7) {
            ll.reverse(); cout << "Reversed.\n";
        } else if (ch == 8) {
            ll.display();
        } else if (ch == 9) break;
    }
}

void arrayMenu(vector<int>& arr, vector<int>& sorted) {
    while (true) {
        cout << "\n--- Array Menu ---\n";
        cout << "1. Enter array\n2. Display array\n3. Sort array\n4. Binary search\n5. Back\n";
        cout << "Choose: ";
        int ch; cin >> ch;
        if (ch == 1) {
            cin.ignore();
            cout << "Enter integers (comma-separated): ";
            string line; getline(cin, line);
            arr = parseInputArray(line);
            sorted.clear();
        } else if (ch == 2) {
            cout << "Current: "; for (int x: arr) cout << x << " "; cout << "\n";
            cout << "Sorted : "; for (int x: sorted) cout << x << " "; cout << "\n";
        } else if (ch == 3) {
            cout << "1. Merge Sort\n2. Quick Sort\nChoose: ";
            int s; cin >> s;
            if (s == 1) sorted = mergeSort(arr);
            else { sorted = arr; quickSort(sorted, 0, sorted.size()-1); }
            cout << "Sorted array: "; for (int x: sorted) cout << x << " "; cout << "\n";
        } else if (ch == 4) {
            if (sorted.empty()) { cout << "Sort first.\n"; continue; }
            int v; cout << "Value to search: "; cin >> v;
            int idx = binarySearch(sorted, v);
            if (idx >= 0) cout << "Found at index " << idx << "\n";
            else cout << "Not found\n";
        } else if (ch == 5) break;
    }
}

// ========================= Main =========================
int main() {
    LinkedList ll;
    vector<int> arr, sorted;
    while (true) {
        cout << "\n==== Main Menu ====\n";
        cout << "1. Linked List\n2. Array & Sorting\n3. Exit\n";
        cout << "Choose: ";
        int ch; cin >> ch;
        if (ch == 1) linkedListMenu(ll);
        else if (ch == 2) arrayMenu(arr, sorted);
        else if (ch == 3) { cout << "Goodbye!\n"; break; }
    }
    return 0;
}