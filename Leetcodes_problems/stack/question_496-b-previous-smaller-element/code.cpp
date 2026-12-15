#include<iostream>
#include<vector>
#include<stack>
using namespace std;
 
vector<int> prevSmaller(vector<int>& arr) {
    //In this case, we have to find prev smaller number if it exists.
    //lets use stack in order to solve this question.

    stack<int> st;

    int n = arr.size();
    vector<int> ans;

    for(int i = 0; i < n; i++){
        //Lets store the first element. in the stack.

        while(!st.empty() && arr[i] <= st.top()){
            st.pop(); 
        }

        if(st.empty()){
            ans.push_back(-1);
        }else{
            ans.push_back(st.top());
        }

        st.push(arr[i]); 
        //Initlially we have 1 in the stack.
    }
    
    return ans;
}

    

int main()
{
    vector<int> arr = {1, 5, 0,  3, 4, 5};
    //output :         {-1, 1, -1, 0, 3, 4}

    vector<int> ans = prevSmaller(arr); 

    for(int i : ans){
        cout << i << " ";
    }
    cout << endl;

    return 0;

}