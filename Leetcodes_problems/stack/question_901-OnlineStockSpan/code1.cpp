#include<iostream>
#include<vector>
#include<stack>
using namespace std;
 
int main()
{
    //Stock Prices: 
    vector<int> price = {100, 80, 60, 70, 60, 75, 85};

    //Since we have to store keep storing the prevHigh is the current price is smaller. 

    //Now,lets iterate over the vector. 

    //lets create a stack where we going to store the max val.
    stack<pair<int, int>> st;

    int span = 1;

    for(int i = 0; i < price.size(); i++){

        //Now, we have to keep track of the stock spans
        //span of the stock's price in one day is the maximum number of consecutive days 
        // (starting from that day and going backward) for which the stock price was less 
        // than or equal to the price of that day.
        
        while(!st.empty() && price[i] >= st.top().first){
            span = span + st.top().second;
            st.pop();
        }

        st.push({price[i], span}); // The initlial value inside the stack.

    }

    return span;
}