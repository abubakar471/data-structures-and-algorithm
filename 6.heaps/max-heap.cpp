/*
 * 1. Create the ADT of the max heap 
 *
 */
#include <iostream>
using namespace std;

class MaxHeap {
    private:
        int heap_size;
        int capacity;
        int *arr;

        void adjust_upwards() {
            for(int i = heap_size; i > 1; i = i / 2) {
                int parent_pos = i / 2;
                int data_pos = i;

                if(arr[parent_pos] < arr[data_pos]) {
                    cout << "takes logn operation" << endl;
                    int temp = arr[parent_pos];
                    arr[parent_pos] = arr[data_pos];
                    arr[data_pos] = temp;
                } else {
                    cout << "takes 1 operation" << endl;
                    break;
                }
            }
        }

    public:
        // constructor
        MaxHeap(int cap = 10){
            capacity = cap;
            heap_size = 0;
            arr = new int[capacity+1]; // capacity + 1, because our heap adt is internally working on 1-based index
                                       // so, we take 1 extra space to create the heap, for that 1 based indexing
        }

        // destructor
        ~MaxHeap() {
            delete [] arr;
            arr = nullptr;
        }

        // copy constructor: deep copy elements and metadata
        MaxHeap(const MaxHeap &other) {
            capacity = other.capacity;
            heap_size = other.heap_size;
            arr = new int[capacity+1];

            for(int i=0; i < heap_size; i++) {
                arr[i] = other.arr[i];
            }
        }

        int size() {            
            return heap_size;
        }


        void insert(int data) {
            if(heap_size == 0){
                arr[++heap_size] = data;
            } else {
                int last_pos = heap_size+1;
                arr[last_pos] = data;

                ++heap_size;

                adjust_upwards();
            }
        }

        void print() {
            for(int i=1; i <= heap_size; i++) {
                cout << arr[i] << " ";
            }

            cout << "\n";
        }
};

int main() {
    MaxHeap *heap = new MaxHeap(12); // create the heap instance in memory's heap

    cout << "size: " << heap->size() << endl;

    heap->insert(5);

    cout << "size: " << heap->size() << endl;

    heap->print();

    heap->insert(2);

    cout << "size: " << heap->size() << endl;

    heap->print();

    heap->insert(3);

    cout << "size: " << heap->size() << endl;

    heap->print();

    heap->insert(1);

    cout << "size: " << heap->size() << endl;

    heap->print();

    heap->insert(6);

    cout << "size: " << heap->size() << endl;

    heap->print();


    delete heap; // manually free the memory
    heap = nullptr; // good practice to avoid dangling pointers
}
