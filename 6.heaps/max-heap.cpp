/*
 * Create the ADT of the max heap (1-based indexing)
 * 
 * NOTES *
 * In a heap with 1-based indexing:
 * root of the heap is at index 1
 *
 * for a node is at index "i"
 * - its left child is at index = 2*i
 * - its right child is at index = 2*i + 1
 * - its parent is at index = floor(i/2)
 * 
 * ---
 * 
 * In a heap with 0-based indexing:
 * root of the heap is at index 0
 *
 * for a node is at index "i"
 * - its left child is at index = (2*i) + 1
 * - its right child is at index = (2*i) + 2
 * - its parent is at index = floor((i-1)/2)
 */

#include <iostream>
using namespace std;

class MaxHeap {
    private:
        int heap_size;
        int capacity;
        int *arr;

        // push elements upwards
        void bubble_up() {
            for(int i = heap_size; i > 1; i = i / 2) {
                int parent_pos = i / 2;
                int data_pos = i;

                if(arr[parent_pos] < arr[data_pos]) {
                    int temp = arr[parent_pos];
                    arr[parent_pos] = arr[data_pos];
                    arr[data_pos] = temp;
                } else {
                    break;
                }
            }
        }

        // push elements downwards
        void sink_down() {
            // start from the root node
            int parent_pos = 1;

            while(parent_pos < heap_size) {
                int left_child_pos = 2 * parent_pos;
                int right_child_pos = 2 * parent_pos + 1;     
                int greater_child_pos = left_child_pos;

                if(left_child_pos > heap_size) {
                    break;
                }

                if(right_child_pos <= heap_size && arr[left_child_pos] < arr[right_child_pos]) {
                    greater_child_pos = right_child_pos;
                }

                if(arr[parent_pos] < arr[greater_child_pos]) {
                    int temp = arr[parent_pos];

                    arr[parent_pos] = arr[greater_child_pos];
                    arr[greater_child_pos] = temp;

                    parent_pos = greater_child_pos;
                } else {
                    break;
                }
            }
        }

        bool isFull() {
            return heap_size == capacity - 1;
        }

        void grow() {
            capacity = (capacity > 0) ?  capacity *= 2 : 1;
            int *new_arr = new int[capacity];

            for(int i=1; i <= heap_size; i++) {
                new_arr[i] = arr[i];
            }

            delete [] arr;

            arr = new_arr;

        }
    public:
        // constructor
        MaxHeap(int cap = 10){
            capacity = cap + 1; // capacity + 1, because our heap adt is internally working on 1-based index
                                // so, we take 1 extra space to create the heap, for that 1 based indexing
            heap_size = 0;
            arr = new int[capacity];         
        }

        // destructor
        ~MaxHeap() {
            delete [] arr;
            arr = nullptr;
        }

        // copy constructor: deep copy elements and metadata, 
        // this copy constructor will be triggured when you will do the following:
        // 1. Creating object on stack:
        //      MaxHeap heap1 = heap2;
        // 2. Creating object on heap using new and pointers
        //      MaxHeap* heap1 = new MaxHeap(12);
        //      MaxHeap* heap2 = new MaxHeap(*heap1); dereference the heap1 to pass the object into the copy constructor
        MaxHeap(const MaxHeap& other) {
            capacity = other.capacity;
            heap_size = other.heap_size;
            arr = new int[capacity];

            for(int i=1; i <= heap_size; i++) {
                arr[i] = other.arr[i];
            }
        }

        // copy assignment operator: guard against self assignment, free old buffer and deep copy
        MaxHeap& operator=(const MaxHeap& other) {
            // guard against self assignment. e.g. heap1 = heap2, 
            // here "this" is the memory address of the left hand object and &other is the memory address of the right hand object. 
            //
            if(this == &other) {
                return *this;
            }

            // 1. free old buffer first that was set for arr in the heap
            delete [] arr;

            // 2. perform deep copy now, so we can do e.g. heap1 = heap2 and heap1's old data get updated with heap2 data
            capacity = other.capacity;
            heap_size = other.heap_size;
            arr = new int[capacity];

            for(int i=1; i <= heap_size; i++) {
                arr[i] = other.arr[i];
            }

            // return current object as *this dereferences the "this" pointer to return the actual updated "MaxHeap" object, 
            // completeing the assignment, so, heap1=heap2 is done
            return *this;
        }

        int size() {            
            return heap_size;
        }


        void insert(int data) {
            if(isFull()) {
                grow();
            }

            if(heap_size == 0){
                arr[++heap_size] = data;
            } else {
                int last_pos = heap_size+1;
                arr[last_pos] = data;

                ++heap_size;

                bubble_up();
            }
        }

        int remove() {
            if (heap_size == 0 ) {
                cout << "can't remove from empty heat" << endl;
                return -1;
            } else {
                int root = arr[1];
                int last_element = arr[heap_size];

                // delete the root and place the last element in the root position, and bring the root in last element's position
                arr[1] = last_element;
                arr[heap_size] = root;

                --heap_size;

                sink_down();

                cout << "-----" << endl;
                return root;
            }
        }

        void print() {
            for(int i=1; i <= heap_size; i++) {
                cout << "i: " << i << " : " << arr[i] << "\n";
            }

            cout << "\n";
        }
};

int main() {
    MaxHeap *heap = new MaxHeap(4); // create the heap instance in memory's heap, if you do MaxHeap heap(20), this heap object will be on stack, instead of heap

    int n = 0;

    cout << "enter num of nodes: ";
    cin >> n;


    for (int i = 0; i < n; i++) {
        int input;
        cin >> input;

        heap->insert(input);
    }

    cout << "size: " << heap->size() << endl;

    heap->print();

    for(int i=0; i <= n; i++) {
        heap->remove();
        cout << "size after removing: " << heap->size() << endl;
        heap->print();
    }


    delete heap; // manually free the memory
    heap = nullptr; // good practice to avoid dangling pointers
}
