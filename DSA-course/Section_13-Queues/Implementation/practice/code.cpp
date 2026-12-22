#include<iostream>
#include<list>
using namespace std;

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

    //Lets create functions now. 

    //1) front()
    int front(){
        //We have to return the front of the queue element. 
        if(empty()){
            return;
        }

        return head -> data;
    }

    //2)pop 
    void pop(){
        //We would need to pop from the front which is the head of the LL.
        if(head == nullptr){
            cout << "The queue is empty.";
            return;
        }
        Node* temp = head;

        head = temp -> next;

        delete temp;
    }

    //3) push(int val)
    void push(int val){

        Node* newNode = new Node(val);

        //If there is any data that needs to be pushed. It would need to go at the very
        //back. In this case of LL, it would be the tail of it. 
        if(head == nullptr){
            head = tail = newNode;
        }
        
        newNode -> data = val;

        tail = newNode;
    
    }

    //4) empty function
    bool empty(){
        if(head == nullptr){
            return true;
        }
        return false;
    }

    //5) print function.
    void print(){
        Node* temp = head;

        while(temp != nullptr){
            cout << temp -> data << " ";
            temp = temp -> next;
        }
    }
};


 
int main()
{
    return 0;
}