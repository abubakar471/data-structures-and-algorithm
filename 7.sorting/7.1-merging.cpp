#include <iostream>
using namespace std;

template <size_t M, size_t N, size_t O>
void merge(const int (&A)[M], const int (&B)[N], int (&C)[O], int m, int n) {
    int i = 0, j = 0, k = 0;

    while (i < m && j < n) {
        if(A[i] < B[j]) {
            C[k++] = A[i++];
        } else {
            C[k++] = B[j++];
        }
    }

    for(; i < m; i++) {
        C[k++] = A[i];
    }

    for(; j < n; j++) {
        C[k++] = B[j];
    }
}

int main() {
    int m = 6, n = 5;

    int A[] = {1,2,3,4,5, 6};
    int B[] = {5,6,7,8,9};
    int C[11] = {};

    merge(A, B, C, m, n);

    for (int i : C) {
        cout << i << " ";
    }

    cout << "\n";

}
