// Linear Search and binary search
#include <iostream>
using namespace std;
void LinearSearch(int arr[], int size, int key){
    for (int i = 0; i<size  ; i++){
        if (arr[i] == key){
            cout << "Key found at index: " << i;
            return;
        }
    }
    cout << "Key does not exist!";
    return;
}

int binarySearch(int arr[], int target ){
    int low = 0;
    int high = sizeof(arr)/sizeof(arr[0]);

    int mid = (low+high)/2;
    
    while(low <= high){
        if (mid == target) return mid;
        if (mid < target) high = mid -1;
        else low = mid+ 1;

 
    }
    return -1;

}