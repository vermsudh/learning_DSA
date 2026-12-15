#include<iostream>
#include<vector>
#include<stack>
using namespace std;
 
int main()
{
    //Stock Prices: 
    vector<int> price = {100, 80, 60, 70, 60, 75, 85};

    //solution                                              

    //1) Lets create a vector that is going to store our span values. 
    vector<int> ans(price.size(), 0);
    //2) We are going to store our prevHigh inside the stack. 
    stack<int> s ;

    
    for(int i = 0; i < price.size(); i++){
        // lets remove less than or equal to values.
        while(s.size() > 0 && price[s.top()] <= price[i]){
            s.pop();
        }

        if(s.empty()){
            ans[i] = i + 1;
        }
        else{
            ans[i] = i - s.top(); // i - prevHigh
        }
        //pushing prevHigh in the stack.
        s.push(i);
    }

    //print the values with our ans. 
    for(int val : ans){
        cout << val << " ";
    }

    cout << endl;

    return 0;
}