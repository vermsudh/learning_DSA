#include<iostream>
#include<vector>
using namespace std;

class Node{
public:
    int data;
    Node* next;
    //constructor. When we create an object. A node should have a val and the pointer. 
    Node(int val){
        data = val;
        next = nullptr;
    }
};

class LinkedList{
//Now we have to create a class. We are going to use Node. 

//First creating our pointers.
Node* head;
Node* tail;

public: 
    LinkedList(){
        head = tail = nullptr;
    }//When we first call the object of LL, this node will point to null with head and tail. 
    //Being ready to attach to the nodes.

    //Functions:

    //1) insert at head. 
    void insertAtHead(int val){

    }

    //2) insert at tail.
    void insertAtTail(int val){

    }

    //3) insert at pos.
    void addAtIndex(int index, int val) {
        
    }

    //4) delete at head. 
    void deleteAtIndex(int index) {
        if(head == nullptr) return;

        Node* temp = head;

        for(int i = 0; i < index; i++){
            temp = temp -> next;
        }

        //Now temp is that pos.
        //There might be three cases. 

        //It could be at head. 
        if(temp == head){
            delete head;
            return;
        }
        //if node is in the middle. //Then we would have to 
        else if(temp -> next == nullptr ){// if the node is at tail.

            

        }else{ //or it is in the middle/

            //In this case, we just have to delete the node. 
            //Make sure we presvere the next node and prev. 

            

        }

    }

    //5) delete at tail

    //6) delete by value/ index

    //7) get size of the List. 

    //8) revrse the LL
    void reverse(){
        Node* prev = nullptr;
        Node* curr = head;
        Node* next;

        while(curr != nullptr){
            next = curr -> next;

            curr -> next = prev;

            prev = curr;
            curr = next;
        }

    }

    //9) Search
    

    //10) print : print all the nodes of the LL
    void print(){
        Node* temp = head;

        while(temp != nullptr){
            cout << temp -> data << " -> ";
            temp = temp -> next;
        }
        cout << endl;
    }





};


 
int main()
{
    return 0;
}