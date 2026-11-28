#include <iostream>
#include <string>

using namespace std;

const int TABLE_SIZE = 10;
int EMPTY = -1;
int DELETED = -2;


struct Student{
    long long prn;
    string name;
    
    Student(){
        prn = EMPTY;
        name = "";
    }
};


class HashTable{
    private:
        Student table[TABLE_SIZE];
        int current_size;
        
        int hashFunction(long long prn){
            return prn%TABLE_SIZE;
        }
    public:
        HashTable(){
            current_size = 0;
        }    

    // Insert a key

    void insertKey(long long prn, string name){
        if (current_size == TABLE_SIZE){
            cout << "Table is Full" << endl;
            return;
        }

        int index = hashFunction(prn);
        int original_index = index;

        while(table[index].prn != EMPTY && table[index].prn != DELETED){
            if (table[index].prn == prn){
                cout << "Record already exists!" << endl;
                return;
            }
            index = (index+1)%TABLE_SIZE;
        }

        // Insert the record
        table[index].name  = name;
        table[index].prn = prn;
        current_size++;
        cout << "Record Entered Successfully";
    }


    // Search for a key

    void searchKey(long long prn){
        int index = hashFunction(prn);
        int original_index = index;

        while (table[index].prn!=EMPTY){
            if (table[index].prn == prn){
                cout << "Record found at index" << index;
                return; 
            }
        index = (index + 1)%TABLE_SIZE; 

        if (index == original_index) break;
        }
        cout << "Record not found";
    }

    // Delete a Key

    void deleteKey(long long prn){
        int index = hashFunction(prn);
        int original_index = index;

        while (table[index].prn!=EMPTY){
            if (table[index].prn == prn){
                table[index].prn = DELETED;
                table[index].name = "";
                current_size--;
                return;
            }
         index = (index+1)%TABLE_SIZE;   
         if (index == original_index) break;
        }
        cout << "Does not exist";
    }
};


