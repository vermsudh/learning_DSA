#include<iostream>
#include<vector>
using namespace std;

class MyCircularQueue {
    //We have to design a circular Queue in this question. 

    //A queue has two ends. Front and back. 

    //Whever we insert first in the queue will be popped out at first unlike stack where we the first insertion will be the last one to be 
    //popped out. 
    //Now, A circular Queue has a fixed size mentioned when we create it. 
    //Lets say. we have a capacity of 3 elements. We would have to insert the elements and we can't put more than 3 elements in the 
    //circular queue. That is when we know that it is full. 

    //So, if the currentSize == size => queue is full.
    //When there is no element inside the queue (currentSize) == 0 => emnpty.

    //Since we have to design class of Circular Queue. 
    //lets define its properties.

    int front, rear; //These are the variables that exist on the first and last int elements.

    //We will be using an array in this since we know that we will be given a fixed size when we initiate any queue. 
    //We will be defining the arr in the form of a pinter. A pointer is going to keep the memrory address information of the other element. 
    //It will be used to connect out front-element to the back element in order to form a circular queue instead of linear array like structure. 

    int* arr;
    //We will have a capacity which will be the size of the array and the currentSize which will keep track of the size as we enque and deque the 
    //elements from the array. 
    int capacity, currentSize;
    
public:
    MyCircularQueue(int size) {
        //This is our constructor. 
        //What things do we have to initlize when we first create an object called MyCircularQueue.
        //We need to define the its capacity. Since size will be passed in the parameter. 
        capacity = size;

        //Now, we have currentSize = 0 at first when there is no element. 
        currentSize = 0;

        //Now, we whave to define the front and rear element indexes. As we can access the values using the indexes of array.
        //We know front will always be the first element which is always going to be on the 0'th index. 
        //But the rear will keep on chanching according to the elements we have added in the array. 
        //So lets just define front and keep rear as -1 as we are going to initlize this as we insert and pop the element from the array.
        front = 0, rear = -1;

        //Now comes the array where we would have to create a new object of int with a capacity.
        arr = new int[capacity];

    }
    
    bool enQueue(int value) {
        // Now for the enque. We have to make sure that if the queue is already full. In that case, we should not add more elements. 
        //Edge case would be to check if currentSize == capacity, then return false. 
        if(isFull()){
            return false;
        }
        //Otherwise, we have to add the elements. 
        //Now Suppose we have 3 elements in the CQ. We would like to add elements one by one. 
        //At first iteration when we call this function this will return true only if we added the value in the arr. If not, then it will return false. 
        //At first suppose we add 1. The currentSize would be 1 and the front and rear would be at 0. 
        //We know that we have already defined front at 0 so we have to point rear at the right index according to the currentSize of the array.
        //According to this, rear would be rear = rear + 1; every single time as we call the function in order to point it to the right index.
        //so front is =0 and rear is = -1 + 1 => 0
        //Now we call this function again. 
        //It would be 2. So the front will be still at 0 and rear is at 0 + 1; Now at 1. 
        //Then rear at 2 when we add one more element. 
        //We know that now the capacity has reached. We can't add any other elements. We would have to deque first and then push any element in the 
        //circular queue. 
        //So Suppose we have done that now. we have to add again. The rear will move to rear = 2 + 1; which is exceeding the index value according its size. 
        //This will throw us an error. 
        //In order to make sure it always stay in the range of 0 to 2. We would have to calculate rear by getting its mopdulus wiht the capacity whcih is 3. 
        //Which will make sure that rear always stay in the right range as the capacity. 

        rear = (rear + 1) % capacity;

        arr[rear] = value;

        //currentSize will increase. 
        currentSize++;

        return true;
    }
    
    bool deQueue() {
        //Now we have to deque. IN this case, we would ahve to shift the front only as the front needs to be popped out from the array. 
        if(isEmpty()){
            return false;
        }
        //We would ahve to do the same things as we did in the rear to shift the index to the right place. 
        front = (front + 1) % capacity;

        currentSize--;

        return true;
    }
    
    int Front() {
        //For this we have to return the front element.
        //We can return -1 if there is no element. -> edge case. 
        if(isEmpty()){
            return -1;
        }
        return arr[front];
    }
    
    int Rear() {
        if(isEmpty()){
            return -1;
        }
        return arr[rear];
    }
    
    bool isEmpty() {
        //Lets complete the isEmpty and isFull as it will easy to define these. 
        if(currentSize == 0){
            return true;
        }
        return false;
    }
    
    bool isFull() {
        if(currentSize == capacity){
            return true;
        }
        return false;
    }
};

/**
 * Your MyCircularQueue object will be instantiated and called as such:
 * MyCircularQueue* obj = new MyCircularQueue(k);
 * bool param_1 = obj->enQueue(value);
 * bool param_2 = obj->deQueue();
 * int param_3 = obj->Front();
 * int param_4 = obj->Rear();
 * bool param_5 = obj->isEmpty();
 * bool param_6 = obj->isFull();
 */
 
int main()
{
    return 0;
}