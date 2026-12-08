#include<iostream>
#include<list>
using namespace std;
 

class Stack{
    //Since we are going to use vector to form a stack container. 
    //Lets create a linked list. 
    list<int> ll;

//Lets create all the functions.
public:
    //1) push function
    void push(int val){
        //We are going to always push a value in the list and make that as head. 
        ll.push_front(val);
    }

    //2) top function
    int top(){
        return ll.front();
    }

    //3 pop function
    void pop(){
        //Now, we have to delete the value 
        ll.pop_front();
    }

    //4) empty()
    bool empty(){
        return ll.size() == 0;
    }
    //5) 
   
};
 
int main()
{
    //Lets create a stack

    Stack s;

    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);
    s.push(50);

    //In order to print the stack values. We can use a loop. 
    //We will need to keep on printing till the vector is not empty. 
    ///as we are going to pop the last value after printing it. 

    while(!s.empty()){
        cout << s.top() << " ";
        //now pop it from the vector to print the next value. 
        s.pop();
    }
    cout << endl;
    
    return 0;
}