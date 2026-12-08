#include<iostream>
#include<list>
using namespace std;

class Stack{
    list<int> ll;

public: 
    //When we are going to insert a new val. the head of the LL needs to be updated. 
    //1) push 
    void push(int val){
        ll.push_front(val);
    }
    //2) top function
    int top(){
        return ll.front();// we would have to return the top of the LL. 
    }
    //3) pop the element from the LL.
    void pop(){
        ll.pop_front();
    }
    //4) return the top
    int top(){
        return ll.front();
    }
    bool empty(){
        return ll.size() == 0;
    }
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
    cout << endl; // 30 20 10

    return 0;
}