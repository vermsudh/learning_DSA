#include<iostream>
#include<vector>
using namespace std;

class CircularQueue{

    //We are going to create pointer arr.
    int* arr;
    int currSize, capacity;

    int f, r;

public: 
    CircularQueue(int size){
        currSize = 0;
        capacity = size;
        arr = new int[capacity];
        f = 0; //Initlize the front pointer at start of the array.
        r = -1; // initlizing the rear value as -1 for now. 
    }

    //Functions. 
    //1) push function : add element at the rear of the arr.
    void push(int data){ // o(1)
        if(currSize == capacity){
            cout << "The Circular Queue is full" << endl; 
            return;
        }
        r = (r + 1) % capacity;
        arr[r] = data;
        currSize++;

        
    }

    //2) pop function : removes the front.
    void pop(){// o(1)
        //First we check if the size is 0 or not. 
        if(empty()){
            cout << "The size of the circular is 0" << endl;
            return;
        }
        //Pop means that we have to delete the element at front pos. 

        // Pop 1 value (deQueue()):

        // front = (0 + 1) % 3 = 1 (now points to 1)

        // currentSize = 2 (index 0 is now free to reuse!)


        f = (f + 1) % capacity;
        currSize --;
    }

    //3) front function : return the element present at the front of the array
    int front(){// o(1)
        if(empty()){
            return -1;
        }
        return arr[f];
    }

    //4) empty function to check if the queue is empty or not.
    bool empty(){// o(1)
        if(currSize == 0){
            return true;
        }
        return false;
    }
    //5) print function
    void print(){
        while(currSize > 0){
            cout << arr[f] << " ";
            pop();
        }
        cout << endl;
    }

};
 
int main()
{

    CircularQueue cq(3);

    cq.push(1);
    cq.push(2);
    cq.push(3);
    cq.push(4);

    cq.print();

    cq.push(4);
    cq.push(5);
    cq.push(6);

    cq.print();

    return 0;
}