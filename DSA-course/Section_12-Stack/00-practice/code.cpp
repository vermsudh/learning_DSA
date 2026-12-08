#include<iostream>
#include<vector>
using namespace std;

//stack using vectors.

//Lets create a class in order to implement the stacks. 

class Stack{
    //Since we are going to use vector to form a stack container. 
    //Lets create a vector. 
    vector<int> v;

//Lets create all the functions.
public:

    // Lets create the functions. 

    //1) push functions which will push the value inside the stack. 
    //Since stack is a LIFO structure which means it is Last in First Out. 
    //So when we push any element in the vector, it would need to be inserted from the back always. 
    void push(int val){
        v.push_back(val);
    }

    //2) top() This should print the last value store in the vector. 
    //Since it has to return an int val 
    int top(){
        //Since we have to return the top which is back value. 
        return v[v.size() -1];
    }

    //3) pop()
    //In this case, we have to delete the inserted value. 
    void pop(){
        //We would have to use function from vector in order to remove this last value 
        v.pop_back();
    }

    //4) empty() which will check if the vector is empty or not. 
    bool empty(){
        return v.size() == 0;
    }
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