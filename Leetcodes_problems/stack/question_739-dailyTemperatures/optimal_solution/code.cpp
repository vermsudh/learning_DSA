#include<iostream>
#include<vector>
#include<stack>
using namespace std;

vector<int> dailyTemperatures(vector<int>& temp) {
    //We have an array of temperatures. 

    //Lets find the size of the temp and store it in n.
    int n = temp.size();

    //Now we have the size of the temp.
    //We are going to create a vector of size n and assign value 0 by default as
    //we are only going to update the value of the warmest day count when we see them.
    //For example if we have second last dat where the temp is 76. We know that the temp
    // are decreasing from this point. We will not be able to find any warmest dat in this case.
    // So the ans should remain 0.

    vector<int> ans(n, 0);

    stack<pair<int, int>> st;

    for(int  i = 0; i < n; i++){

        //Now we need to compare each temp val with the next day and see if we can find a warmer day.
        //Since we have to keep on finding this value until the loop ends. 
        //We would need another loop.

        //The moment, we find a warmer temp, we are going to assign this index inside the ans vector. 
        //and then pop out the value from the stack.

        while(!st.empty() && temp[i] > st.top().first){
            //Lets store the index of the prev day.
            int prevIndex = st.top().second;
            ans[prevIndex] = i - prevIndex;
            st.pop();
        }

        //Now inside the loop we need to insert our first value and its day index which is 0 and temp is 73
        //We are going to store this inside the stack.
        st.push({temp[i], i});

    }

    return ans;

}
 
int main()
{

    vector<int> temperatures = {73,74,75,71,69,72,76,73};

    vector<int> ans = dailyTemperatures(temperatures);

    for(int val : ans){
        cout << val << " ";
    }
    cout << endl;

    return 0;
}