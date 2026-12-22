#include<iostream>
#include<list>
using namespace std;

//We would need to create a LinkedList class from scratch
class Node{
    public: 
        int data;
        Node* next;

    Node(int val){
        data = val;
        next = nullptr;
    }
};

class Queue{
    Node* head;
    Node* tail;

public:     
    Queue(){
        head = tail = nullptr;
    }
    //Functions of the queue.

    //1) push function to be implemented in the queue.
    //We would have to push a node at the back which is the tail of the LL.
    void push(int data){//O(1)
        Node* newNode = new Node(data);

        if(empty()){
            head = tail = newNode;
        }else{
            tail -> next = newNode;
            tail = newNode;
        }
    }

    //2) pop() 
    //We would have to remove the head of the LL and assign the next node as 
    //the new head. 
    void pop(){
        if(empty()){
            cout << "The LL is empty";
            return;
        }// O(1)

        Node* temp = head;

        head = temp -> next;

        if(head == nullptr){
            tail = nullptr;
        }

        delete temp;
        
    }

    //3) Now, we would have 
    int front(){ // this will return the front which is head of the LL.
        if(head == nullptr) return -1;

        return head -> data;
    }

    //4) empty : Which is going to return 1 which is true if the LL has no nodes.
    //Otherwise, it will return false.
    bool empty(){//O(1) 
        if(head == nullptr){
            return true;
        }
        return false;
    }

    //5) Print function to print the queue. 
    void print(){
        if(head == nullptr){
            cout << "The queue is empty." << endl;
        }else{
            Node* temp = head;
            while(temp != nullptr){
                cout << temp -> data << " ";
                temp = temp -> next;
            }
            cout << endl;
        }
    }
};


int main()
{

    Queue q1;

    q1.push(1);
    q1.push(2);
    q1.push(3);
    q1.push(4);
    q1.push(5);

    q1.print();

    q1.pop();

    q1.print();

    return 0;
}