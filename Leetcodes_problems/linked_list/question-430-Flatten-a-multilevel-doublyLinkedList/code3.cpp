#include<iostream>
#include<vector>
using namespace std;

class Node{
    public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
};

Node* flatten(Node* head){

    //Base Case :
    if(head == nullptr){
        return head;
    }

    //We have been given a Doubly LL in which we have prev pointer, next pointer and a child pointer. 
    //A child pointer is eithe pointing to nullptr or a child node. 

    //We have to flatten the DLL from multilevel to one level.

    //We would have to to make a temp pointer that will iterate over the DLL.
    
    Node* curr = head; // this curr will traverse over the DLL. 

    //Now, curr -> child will point to child nodes. -> next will point to next node in the same level

    //Lets iterate over this DLL. 
    //Since we would like to iterate until we find our tail. 

    while(curr != nullptr){
        
        //Now, we need to know how the find where is the child nodes? 
        
        //Example of the DLL that we have to return 

        //Input: head = [1,2,3,4,5,6,null,null,null,7,8,9,10,null,null,11,12]
        //Output: [1,2,3,7,8,11,12,9,10,4,5,6].

        //If we have three level DLL. Then firstly we have to find the first child node. 
        // Once we find the first child node. We have to break the connection of the next node.
        //which is node 4 and join Node 3 with Node 7 instead. 
        //After this, we have to follow the same step. 
        //Iterate and move curr until we see any child nodes. 
        // If we see it, then we will have to move node 8 to node 11 and so on. 
        //If you notice, we are doing the same operations. Therefore, we would need to solve
        // this question using recursion in order to solve it in the most optamized form. 

        //First, lets try to detect the child nodes.
        //We know that when the curr-> child != nullptr, then we will have our child nodes. 

        if(curr -> child != nullptr){

            //Now we have to break the connection between Node 3 and Node 4 and join Node 3 to Node 7
            // Sinc we have to later join the Tail back to Node 4. We would have to preserve the 
            // nodes location to help us join them. 
            Node* next = curr -> next; 
            //This will help us to find the child nodes.

            //Dry Run : 
            //curr starts at node 1 -> 2 -> 3 -> 7 

            //When curr reaches at Node 3, we will be able to find our child node. 

            //Now we have to break the connection between Node 3 and Node 4 and join Node 3 to Node 7
            // Sinc we have to later join the Tail back to Node 4. We would have to preserve the 
            // nodes location to help us join them. 

            //now when we find our child node. We will have to make that first node of the child
            //to be a new head as it is the starting point of the new level DLL. 

            //Therefore, we have to make Node 7 as newHead. 

            //Since we are going to perform this step again, so we would have to 
            //call our Flatten function again and pass new Head. 
            //We know that curr-> child is the new Head. We are going to pass this. 

            //curr -> next should point to newHead now. 
            curr -> next = flatten(curr -> child); 
            
            curr -> next -> prev = curr;

            //Its previous should point back to Node 3 for example. 
            
            curr -> child = nullptr;//disconnecting the curr -> next to nullptr which is Node 3 to 
            //Node 4. 

            //We also need to find the tail in order to connect the tail back to the next node where the child node 
            //initiated. 
            //In order to find the tail. We would need to find when our curr is reaching to the node before the it 
            //is pointing to nullptr. 
            while(curr ->next != nullptr){
                curr = curr -> next;
            }

            //Now, we have to connect the tail the node which is the next node. Node 9 and 4 for example.
            if(next != nullptr){
                curr -> next = next;
                next -> prev = curr;
            }

        }
        //Now the older curr -> child should point to nullptr as we have established a new 
        //connection.
        curr = curr -> next; // this will increment the nodes.
    }
    return head;
}
 
int main()
{
    return 0;
}