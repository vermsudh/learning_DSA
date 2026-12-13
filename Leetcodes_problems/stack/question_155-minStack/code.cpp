#include<iostream>
#include<vector>
#include<stack>
using namespace std;

class MinStack {
public:

    stack<pair<int, int>> st;

    MinStack(){}
    
    void push(int val) {
        //We are going to save the minValue in the second value of the pair. 
        if(st.empty()){
            st.push({val, val});
        }else{
            int minVal = st.top().second;
            if(val >= st.top().second){
                st.push({val, minVal});
            }else{
                st.push({val, val});
            }
        }
    }
    
    void pop() {
        if(st.empty()){
            return;
        }
        st.pop();
    }
    
    int top() {
        if(st.empty()){
            return -1;
        }
        return st.top().first;
    }
    
    int getMin() {
        if(st.empty()){
            return -1;
        }
        return st.top().second;
    }
    bool empty(){
        return st.empty();
    }
};

 
int main()
{

   MinStack minStack; 

    minStack.push(1);
    minStack.push(2);
    minStack.push(0);
    minStack.getMin(); // return 0
    minStack.pop();
    minStack.top();    // return 2
    minStack.getMin(); // return 1

    while(!minStack.empty()){
        cout << minStack.top() << " ";
        minStack.pop();
    }

    return 0;
}