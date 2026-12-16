
#include <iostream>
using namespace std;


int findMax(int arr[], int n) {
    if (n == 1)
        return arr[0];

    int maximum = findMax(arr, n - 1);

    return (arr[n - 1] > maximum)
        ? arr[n - 1] : maximum;
}


int findMaxIndex(int arr[], int n) {
    if (n == 1)
        return 0;

    int index = findMaxIndex(arr, n - 1);

    return (arr[n - 1] > arr[index])
        ? n - 1 : index;
}


bool subsetSum(int arr[], int n, int target) {
    if (target == 0)
        return true;

    if (n == 0 || target < 0)
        return false;

    return subsetSum(arr, n - 1, target - arr[n - 1])
        || subsetSum(arr, n - 1, target);
}


void removeElement(int arr[], int n, int index) {
    if (index >= n - 1)
        return;

    arr[index] = arr[index + 1];

    removeElement(arr, n, index + 1);
}


int magicNumber(int arr[], int n) {
    if (n < 2)
        return -1;

    int index = findMaxIndex(arr, n);
    int maximum = arr[index];

    removeElement(arr, n, index);

    if (subsetSum(arr, n - 1, maximum))
        return maximum;

    return magicNumber(arr, n - 1);
}

int main() {
    int arr[] = { 2, 3, 5, 8, 13 };
    int size = 5;

    int result = magicNumber(arr, size);

    if (result != -1)
        cout << "Magic Number: " << result;
    else
        cout << "No Magic Number Found";

    return 0;
}
