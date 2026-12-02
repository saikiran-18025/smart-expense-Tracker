
#include <iostream>
#include <vector>
using namespace std;

class ExpenseTracker {
    vector<long long> expenses;
    vector<long long> tree;
    int n;

public:
    ExpenseTracker(vector<long long> arr) {
        expenses = arr;
        n = arr.size();
        tree.resize(4 * n, 0);
        build(1, 0, n - 1);
    }

    // Function 1: Build Segment Tree
    void build(int node, int start, int end) {
        if (start == end) {
            tree[node] = expenses[start];
            return;
        }

        int mid = (start + end) / 2;

        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);

        tree[node] = tree[2 * node]
                   + tree[2 * node + 1];
    }

    // Function 2: Update daily expense
    void update(int node, int start, int end,
                int index, long long value) {

        if (start == end) {
            expenses[index] = value;
            tree[node] = value;
            return;
        }

        int mid = (start + end) / 2;

        if (index <= mid)
            update(2 * node, start, mid, index, value);
        else
            update(2 * node + 1, mid + 1,
                   end, index, value);

        tree[node] = tree[2 * node]
                   + tree[2 * node + 1];
    }

    // Function 3: Range sum query
    long long query(int node, int start, int end,
                    int left, int right) {

        // No overlap
        if (right < start || left > end)
            return 0;

        // Complete overlap
        if (left <= start && end <= right)
            return tree[node];

        // Partial overlap
        int mid = (start + end) / 2;

        return query(2 * node, start, mid, left, right)
             + query(2 * node + 1, mid + 1,
                     end, left, right);
    }

    // Function 4: Display all expenses
    void display() {
        cout << "\n--- Daily Expenses ---\n";

        for (int i = 0; i < n; i++) {
            cout << "Day " << i + 1
                 << ": Rs. " << expenses[i] << endl;
        }
    }

    // Function 5: Display total expenses
    long long totalExpense() {
        return tree[1];
    }
};

int main() {
    int n, choice;

    cout << "===== SMART EXPENSE TRACKER =====\n";
    cout << "Enter number of days: ";
    if (!(cin >> n) || n <= 0)
        return 0;
    vector<long long> arr(n);
    cout << "Enter daily expenses:\n";
    for (int i = 0; i < n; i++) {
        cout << "Day " << i + 1 << ": ";
        if (!(cin >> arr[i]) || arr[i] < 0)
            return 0;
    }
    ExpenseTracker tracker(arr);

    while (true) {
        cout << "\n===== MAIN MENU =====\n";
        cout << "1. Display daily expenses\n";
        cout << "2. Update expense\n";
        cout << "3. Calculate range expenses\n";
        cout << "4. Calculate total expenses\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice))
            break;
        switch (choice) {
            case 1:
                tracker.display();
                break;
            case 2: {
                int day;
                long long amount;
                cout << "Enter day to update: ";
                cin >> day;
                cout << "Enter new expense: ";
                cin >> amount;
                if (!cin)
                    return 0;
                if (day >= 1 && day <= n && amount >= 0) {
                    tracker.update(1, 0, n - 1,
                                   day - 1, amount);

                    cout << "Expense updated successfully!\n";
                } else {
                    cout << "Invalid day or amount!\n";
                }
                break;
            }
            case 3: {
                int l, r;
                cout << "Enter starting day: ";
                cin >> l;
                cout << "Enter ending day: ";
                cin >> r;
                if (!cin)
                    return 0;
                if (l >= 1 && r <= n && l <= r) {
                    cout << "Total expenses from Day "
                         << l << " to Day " << r
                         << ": Rs. "
                         << tracker.query(1, 0, n - 1,
                                          l - 1, r - 1)
                         << endl;
                } else {
                    cout << "Invalid range!\n";
                }
                break;
            }
            case 4:
                cout << "Overall expenses: Rs. "
                     << tracker.totalExpense() << endl;
                break;
            case 5:
                cout << "Thank you for using Expense Tracker!\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
    return 0;
}
