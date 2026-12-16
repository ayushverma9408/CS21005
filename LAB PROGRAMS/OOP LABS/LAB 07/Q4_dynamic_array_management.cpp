#include <bits/stdc++.h>
using namespace std;

class Array {
    int *a;
    int sz;
    int cap;

public:
    explicit Array(int capacity) : a(new int[capacity]), sz(0), cap(capacity) {
        if (capacity <= 0)
            throw invalid_argument("Capacity must be positive.");
    }

    // Prevent accidental shallow copies of the dynamically allocated array.
    Array(const Array &) = delete;
    Array &operator=(const Array &) = delete;

    bool insert(const int &x) {
        if (sz == cap) {
            cout << "Array is full.\n";
            return false;
        }
        a[sz++] = x;
        return true;
    }

    bool deleteAt(const int &pos) {
        if (pos < 0 || pos >= sz) {
            cout << "Invalid index.\n";
            return false;
        }

        for (int i = pos; i < sz - 1; i++)
            a[i] = a[i + 1];

        sz--;
        return true;
    }

    int search(const int &x) const {
        for (int i = 0; i < sz; i++)
            if (a[i] == x)
                return i;
        return -1;
    }

    void display() const {
        if (sz == 0) {
            cout << "Array is empty.\n";
            return;
        }

        for (int i = 0; i < sz; i++)
            cout << a[i] << ' ';
        cout << '\n';
    }

    ~Array() {
        delete[] a;
        cout << "Dynamic array has been destroyed.\n";
    }
};

int main() {
    int capacity;
    cout << "Enter array capacity: ";
    cin >> capacity;

    if (capacity <= 0) {
        cout << "Capacity must be positive.\n";
        return 0;
    }

    Array ar(capacity);
    int ch;

    do {
        cout << "\n1. Insert\n2. Delete by index\n3. Search\n4. Display\n0. Exit\nChoice: ";
        cin >> ch;

        if (ch == 1) {
            int x;
            cout << "Enter element: ";
            cin >> x;
            ar.insert(x);
        } else if (ch == 2) {
            int p;
            cout << "Enter index to delete (0-based): ";
            cin >> p;
            ar.deleteAt(p);
        } else if (ch == 3) {
            int x;
            cout << "Enter element to search: ";
            cin >> x;
            int p = ar.search(x);
            if (p == -1) cout << "Element not found.\n";
            else cout << "Found at index " << p << ".\n";
        } else if (ch == 4) {
            ar.display();
        } else if (ch != 0) {
            cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    return 0;
}
