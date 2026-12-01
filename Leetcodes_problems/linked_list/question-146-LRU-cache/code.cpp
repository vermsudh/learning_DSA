#include<iostream>
#include<vector>
using namespace std;

class LRUCache {
public:

    //Need to created a class Node which should contain the following 
    //1) pointers -> next and prev 2) int key and value. 
    class Node{
    public:
        int key, val;
        Node* next;
        Node* prev;
        //Create a constructor of Node class. 
        Node(int k, int v){
            key = k;
            val = v;
            prev = next = nullptr;
        }
    };

    //2) Initlize new head and new tail as -1 to handle special cases and not to have nullptrs in the DLL. 
    Node* head = new Node(-1, -1);
    Node* tail = new Node(-1, -1);

    unordered_map<int, Node*> m;
    int limit; // where we are going to store our capacity. 

    //Lets create two helper functions which will help us to add and delete any node.

    //1) addNode(Node *) which is O(1)
    void addNode(Node* newNode){
        Node* oldNext = head -> next;

        head -> next = newNode;
        oldNext -> prev = newNode;

        newNode -> next = oldNext;
        newNode -> prev = head;
    }
    //2) deleteNode(Node* oldNode) which is O(1)
    void delNode(Node* oldNode){
        Node* oldPrev = oldNode -> prev;
        Node* oldNext = oldNode -> next;

        oldPrev -> next = oldNext;
        oldNext -> prev = oldPrev;
    }

    LRUCache(int capacity) {
        limit = capacity;
        //connect both nodes. 
        head -> next = tail;
        tail -> prev = head;
    }
    
    int get(int key) {
        //Get function is to get the key values. 

        //if the key does not exist in the map -> return -1
        if(m.find(key) == m.end()){
            return -1;
        }

        Node* ansNode = m[key];

        int ans = ansNode -> val;

        m.erase(key); //delet the key
        delNode(ansNode);//delete the node first.
        

        addNode(ansNode);//add the new node which is going to be at MR

        m[key] = ansNode;//Insert the new node in the map. 

        return ans;
    }
    
    void put(int key, int value) {
        //Corner case #1
        //We need to check if any node exists with the same key or not? 
        //If it does then, we would have to update it with the latest value. 
        if(m.find(key) != m.end()){
            Node* oldNode = m[key]; //which node to delete?
            //create a function delete Node. 
            delNode(oldNode);
            m.erase(key); // delete that key from the map. 
        }
        //Corner case #2
        //We have to make sure that we keep checking the limits which is the 
        //capacity of the DLL. We do not want to add three nodes in the DLL
        //if we have capacity = 2;
        if(m.size() == limit){
            m.erase(tail -> prev -> key);
            delNode(tail -> prev);
        }

        Node* newNode = new Node(key, value);
        
        addNode(newNode);// We would need to add the nodes. 
        m[key] = newNode;  //we need to store that into the map. 
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */


 int main()
{
    return 0;
}