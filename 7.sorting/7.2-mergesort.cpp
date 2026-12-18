#include<iostream>
#include <vector>
using namespace std;

void merge(vector<int> &A, vector<int> &B, int low, int mid, int high) {
    int i = low; // pointer for left subarray
    int j = mid + 1; // pointer for right subarray
    int k = low; // pointer for the auxiliary array

    while(i <= mid && j <= high) {
        if(A[i] <= A[j]) {
            B[k++] = A[i++];
        } else {
            B[k++] = A[j++];
        }
    }

    // copy remaining elements from the left subarray
    while(i <= mid) {
        B[k++] = A[i++];
    }

    // copy remaining elements from the right subarray
    while(j <= high) {
        B[k++] = A[j++];
    }

    // copy the elements back to the main array A from the auxiliary array B
    for(int l = low; l <= high; l++) {
        A[l] = B[l];
    }
}


void merge_sort(vector<int> &A, vector<int> &B, int low, int high) {
    int mid;

    // subarray has more than 1 element
    if(low < high) {         
        mid = low + (high - low) / 2;

        // merge sort left subarray
        merge_sort(A, B, low, mid); // result will be sorted subarray

        // merge sort right subarray
        merge_sort(A, B, mid+1, high); // result will be sorted subarray

        merge(A, B, low, mid, high);
    }
}

int main() {
    int n;

    cout << "enter number of elements: ";

    if(!(cin >> n) || n <= 0) {
        return 0; // guard against invalid or zero size
    }

    vector<int> A(n);
    vector<int> B(n);

    for(int i=0; i < n; i++) {
        cin >> A[i];
    }

    merge_sort(A,B,0, n-1);

    for(int x : A)  {
        cout << x << " ";
    }

    return 0;
}

