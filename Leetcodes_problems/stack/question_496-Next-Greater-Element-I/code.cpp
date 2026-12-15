#include<iostream>
#include<vector>
using namespace std;

vector<int> nextGreaterElement(vector<int>& arr) {

    //stack will be used to store the prev greater number. 
    stack<int> st;

    //We will run a backwards loop as it will be easy for use to handle the edge cases. 
    int n = arr.size();

    vector<int> ans(n);
    //We are going to store our ans inside this vector. 

    for(int i = n - 1; i >= 0; i--){
        //now we have to keep running a inner loop until we have some value inside the stack to compare
        while(!st.empty() && st.top() <= arr[i]){
            st.pop();
        }

        //Lets insert the values first inside the stack.
        //We know if we are not able to find any element which is greater than top of the stack.
        // we would have to return -1 in this case.

        if(st.empty()){ //if our curr value is always greater than the values stored inside the stack.
            ans[i] = -1;
        }else{
           ans[i] = st.top(); 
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