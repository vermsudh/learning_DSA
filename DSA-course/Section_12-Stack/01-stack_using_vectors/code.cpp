#include<iostream>
#include<vector>
using namespace std;

class Stack{
    //We are going to use vector to build a similar behaviour of a stack. 

    vector<int> v;

    //The most important thing that we need to need to know about our top element. 

    //When we create a stack using vector. We are going to consider the last element 
    //inside a vector considered as the top element of a stack. 

    //Lets create our first function using stacks. 
public: 

    //1) Push function 
    //Whenever we try to push a element, we should add that element at the back of the vector.
    //We would have to push_back a value using a vector. 
    void push(int val){  // O(1)
        //This will insert a value at the back of the vector.
        v.push_back(val);
    }

    //2) top function
    int top(){ // O(1)
        //This return int top that is being stored inside the vector. 
        return v[v.size() - 1];
    }
    //3) pop function
    void pop(){ // O(1)
        //This will delete a value from the back of the vector.
        v.pop_back();
    }
    //4) empty function : It tells us if the stack is empty or not. 
    bool empty(){
        return v.size() == 0;
    }
    //5) print function: We would have to print the stack from back of
    // the vector. 
    //We would have to keep printing the values of stack until we have an
    //empty container and keep on removing the top element since it is a LIFO structure
};
 
int main()
{

    Stack s;

    s.push(10);
    s.push(20);
    s.push(30);

    while(!s.empty()){
        cout << s.top() << " ";
        s.pop();
    }

    return 0;
}