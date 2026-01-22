//
// Created by a on 23/10/25.
//

#include <iostream>

int binary_search(int num, int* arr[]);

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    cout << (binary_search(3, *arr)) << endl;
    return 0;
}
int binary_search(int num, int* arr[]) {
    return binary_search_helper (num, arr, 0, sizeof(arr) / sizeof(*arr[0]) - 1);
}
int binary_search_helper(int num, int* arr, int left, int right) {
    if (num == left + (right - left) / 2) {
        return (left + (right - left) / 2);
    }
    else if (num < left + (right - left) / 2) {
        return binary_search(num, arr, left, right/2);
    }
    else return binary_search(num, arr, (left+right)/2, right );
}