// Selection sort and bubble sort
#include <iostream>
using namespace std;

void selectionSort(int arr[], int size){
    for (int i = 0; i< size; i++){
        int min = i;
        for (int j = i+1; j<size; j++){
            if (arr[j] < arr[min]){
                min  = j;
            }

        }
        int temp = arr[i];
        arr[i] = arr[min];
        arr[min] = temp;
    }
}

void bubbleSort(int arr[], int size){
    for (int i = 0 ; i< size-1; i++){
        for (int j = 0; j<size-i-1; j++){
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
        }
    }
}
