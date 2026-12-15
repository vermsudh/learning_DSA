#include<iostream>
#include<vector>
using namespace std;

vector<int> nextGreaterElement(vector<int>& arr){
    //We have to create a vector which is going to store the next greater number.
    //We know that the next greater number for 6 is going to be 8.
    //ans = {8, 0, 0, 0, 0}

    //Now, for 8, we know that there is no next greater number. 
    //So we would have to return -1. 
    //ans = {8, -1, 0, 0, 0}

    // Next for number 0, we know the next greater is 1. 
    // {8, -1, 1, 0, 0}

    //Next for 1 its going to be 3.
    // {8, -1, 1, 3, 0}

    //Now coming to the last element which is 3. We know there will be no greater number as this
    //is the last number. 
    // {8, -1, 1, 3, -1}

    //In order to solve this question in the most optamized manner. We are going to use stack.

    //We are going to store the greater number inside the stack.
    stack<int> st;

    int n = arr.size();

    vector<int> ans(n); //We have created a vector of n size where we are going to store our ans.

    //if we run a backwards loop. then we will be able to store the next value on the top of the stack.
    // This will reduce the compplexity of the code.

    for(int i = n - 1; i >= 0; i--){
        //Now inside this loop, we will need another loop.
        while(!st.empty() && arr[i] >= st.top()){
            //We are only going to pop from the stack when we have a smaller value stored in ths stack compared to arr[i]
            st.pop();
            //As, we run though this function, we are going store the next greater value on top of the stack.
        }

        //Firstl we have to store the next greater in the stack.
        //But when we do not have any value in the stack which as we are starting from 3. we know that we have to 
        //return -1 in this case. 

        if(st.empty()){
            ans[i] = -1; // Currently i is at last element.
        }else{
            //Now we have a value inside the stack. 
            //We need to insert that value inside 
            ans[i] = st.top(); // we are going to use the top which will store the greater number
        }

        st.push(arr[i]);
    }

    return ans;
}
 
int main()
{

    vector<int> arr = {6, 8, 0, 1, 3};

    vector<int> ans = nextGreaterElement(arr); 

    for(int i : ans){
        cout << i << " ";
    }
    cout << endl;

    return 0;
}