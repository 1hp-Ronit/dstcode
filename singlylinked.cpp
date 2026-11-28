#include <iostream>
#include <string>
using namespace std;

// 1. The Node structure
struct Node {
    int roll;
    string name;
    float marks;
    Node* next;
};

class StudentSystem {
private:
    Node* head = nullptr; // Only tracking the start of the list

public:
    // 2. Add Record (Traverse to the end to add)
    void addRecord(int roll, string name, float marks) {
        Node* newNode = new Node{roll, name, marks, nullptr};
        
        if (head == nullptr) {
            head = newNode; // If list is empty, new node is the head
            return;
        }
        
        Node* temp = head;
        while (temp->next != nullptr) { // Walk to the very last node
            temp = temp->next;
        }
        temp->next = newNode; // Attach new node at the end
    }

    // 3. Delete Record
    void deleteRecord(int roll) {
        if (head == nullptr) return;

        // If the record to delete is the first one
        if (head->roll == roll) {
            Node* toDelete = head;
            head = head->next;
            delete toDelete;
            return;
        }

        Node* temp = head;
        // Stop one node BEFORE the one we want to delete
        while (temp->next != nullptr && temp->next->roll != roll) {
            temp = temp->next;
        }

        // If we found it, bypass it and delete it
        if (temp->next != nullptr) {
            Node* toDelete = temp->next;
            temp->next = temp->next->next;
            delete toDelete;
        }
    }

    // 4. Update Record
    void updateRecord(int roll, float newMarks) {
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->roll == roll) {
                temp->marks = newMarks;
                return;
            }
            temp = temp->next;
        }
    }

    // 5. Search Record
    void searchRecord(int roll) {
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->roll == roll) {
                cout << "Found: " << temp->name << " (Marks: " << temp->marks << ")\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Not found.\n";
    }

    // 6. Sort Records (Simple Bubble Sort by Marks)
    void sortByMarks() {
        if (head == nullptr) return;

        bool swapped = true;
        while (swapped) {
            swapped = false;
            Node* temp = head;

            while (temp->next != nullptr) {
                // If current node has fewer marks than the next, swap their data
                if (temp->marks < temp->next->marks) {
                    swap(temp->roll, temp->next->roll);
                    swap(temp->name, temp->next->name);
                    swap(temp->marks, temp->next->marks);
                    swapped = true;
                }
                temp = temp->next;
            }
        }
    }

    // 7. Display Records
    void display() {
        Node* temp = head;
        while (temp != nullptr) {
            cout << "Roll: " << temp->roll << " | Name: " << temp->name << " | Marks: " << temp->marks << "\n";
            temp = temp->next;
        }
        cout << "-----------------------\n";
    }
};

int main() {
    StudentSystem sys;

    sys.addRecord(101, "Alice", 85.5);
    sys.addRecord(102, "Bob", 92.0);
    sys.addRecord(103, "Charlie", 78.0);

    cout << "Original List:\n";
    sys.display();

    cout << "Searching for Roll 102:\n";
    sys.searchRecord(102);

    cout << "\nUpdating Charlie's marks to 80...\n";
    sys.updateRecord(103, 80.0);

    cout << "\nSorting list by Marks (Descending)...\n";
    sys.sortByMarks();
    sys.display();

    cout << "Deleting Alice (Roll 101)...\n";
    sys.deleteRecord(101);
    sys.display();

    return 0;
}