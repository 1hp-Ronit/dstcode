#include <iostream>
#include <string>

using namespace std;

struct BookNode{
    
    long long isbn;
    string title;
    BookNode* next;

    BookNode(long long i, string t){
        isbn = i;
        title = t;
        next = nullptr;
    }
};

class LibraryHashTable{
    private:
        static const int TABLE_SIZE = 7;
        BookNode* table[TABLE_SIZE];
        
        int hashFunction(long long isbn){
            return isbn%TABLE_SIZE;
        }

    public:
        // Inititalize all table slots to null ptr
        LibraryHashTable(){
        for (int i = 0; i<TABLE_SIZE ; i++){
            table[i] = nullptr;
        }
    }


    // Insert a key

    void insertBook(long long isbn, string title){
        int index = hashFunction(isbn);

        BookNode* newNode = new BookNode(isbn, title);
        newNode -> next = table[index];
        table[index] = newNode;
        cout << "Inserted";
    }

    // Search for a key
    
    void searchBook(long long isbn){
        int index = hashFunction(isbn);

        BookNode* temp = table[index];

        while(temp != nullptr){
            if (temp-> isbn == isbn){
                cout << "Found";
                return;
            }
            temp = temp->next;
        }
        cout << "Not Found";
    }

    // Delete a key

    void deleteBook(long long isbn){
        int index = hashFunction(isbn);

        BookNode* temp = table[index];
        BookNode* prev = nullptr;

        // Traverse to find the node to delete

        while(temp!= nullptr && temp->isbn!= isbn){
            prev = temp;
            temp = temp->next;
        }

        if (temp == nullptr){
            cout << "Book not found";
            return;
        }

        if (prev == nullptr){
            table[index] = temp->next;
        }
        else{
            prev->next = temp->next;
        }
        delete temp;
        cout << "DELETED";
    }

    void displayTable() {
        cout << "\n--- Library Inventory (Hash Table) ---\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index [" << i << "]: ";
            BookNode* temp = table[i];
            if (temp == nullptr) {
                cout << "EMPTY";
            }
            while (temp != nullptr) {
                cout << "[ " << temp->isbn << " : " << temp->title << " ] -> ";
                temp = temp->next;
            }
            if (table[i] != nullptr) cout << "NULL";
            cout << "\n";
        }
    }




};


int main() {
    LibraryHashTable library;

    // Insert books (using smaller ISBNs for easy mental math testing)
    // 105 % 7 = 0
    // 112 % 7 = 0 (Collision with 105)
    // 101 % 7 = 3
    library.insertBook(105, "The Great Gatsby");
    library.insertBook(112, "1984"); 
    library.insertBook(101, "To Kill a Mockingbird");
    library.insertBook(108, "Moby Dick"); // 108 % 7 = 3 (Collision with 101)

    // Visualize the chains
    library.displayTable();

    // Search operations
    cout << "\nSearching...\n";
    library.searchBook(112); // Exists inside a chain
    library.searchBook(999); // Does not exist

    // Delete operations
    cout << "\nDeleting...\n";
    library.deleteBook(105); // Delete head of a chain
    library.displayTable();

    return 0;
}