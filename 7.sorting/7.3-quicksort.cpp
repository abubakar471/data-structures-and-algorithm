#include<iostream>
#include <vector>
#include <algorithm> // for std::swap
#include <chrono> // for high resolution clock seeeding
#include <random> // for std::mt19937 and std::uniform_int_distribution
using namespace std;

// initialize a global mersenne twister engine seeded with nanosecond clock time
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int partition(vector<int> &A, int low, int high) {
    // 1. pick a uniformly distributed random index in [low, high] (inclusive)
    int randomIndex = uniform_int_distribution<int>(low, high)(rng);

    // 2. swap the random pivot to A[low]
    swap(A[low], A[randomIndex]);

    int pivot = A[low];
    int i = low;
    int j = high;

    while(i < j) {
        while(i <= high && A[i] <= pivot) {
            i++;
        }

        while(j >= low && A[j] > pivot) {
            j--;
        }

        if(i < j) {
            swap(A[i], A[j]);
        }
    }

    swap(A[low], A[j]);

    return j;
}

void quicksort(vector<int> &A, int low, int high) {
    if(low < high) {
        int j = partition(A, low, high);

        quicksort(A, low, j-1);
        quicksort(A, j+1, high);
    }
}
int main() {
    int n = 6;

    vector<int>A = {5,12,5,1,4,6};

    quicksort(A, 0, n-1);

    for(int x : A) {
        cout << x << " ";
    }
}
