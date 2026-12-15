#include<iostream>
#include<vector>
#include<stack>
using namespace std;

int largestRectangleArea(vector<int>& heights) {
    //We need to calculate the max area that can be covered by rectangle in the heights histogram.
    int n = heights.size();

    //We are going to calculate the next greater element and store its indices inside the right vector.
    vector<int> right(n, 0);
    //We have created a right vector of n size which is heights size and currently putting 0 as the default value.

    //Since we have to solve this in O(n) TC. We are going to use stack to solve this using monitronic stack approach.
    stack<int> st;

    //For this we are going to iterate from the back of the loop as it will be easy for us to map the next greater number.
    //We know that for this heights [7,1,7,2,2,4] . The next greater number of index 6 will always be -1 as there is no value after this.

    //We are going to run a backwards loop and store always a greater element inside the stack. if we encounter any element which is smaller than
    //our element stored in the stack. we are going to pop that one out.

    //Next Greater Element.
    for(int i = n - 1; i >= 0; i--){
        while(!st.empty() && heights[i] <= heights[st.top()]){
            st.pop();
        }
        if(st.empty()){
            right[i] = n;
        }else{
            right[i] = st.top();
        }
        st.push(i); // note we always going to store the indices inside the stack.
    }

    //Edge case:  Make sure the current stack is empty for next operation.
    //Now since we have to use the same stack. We have to make sure it is empty.

    while(!st.empty()){
        st.pop();
    }

    //Now we have to find the previous smallest number.

    vector<int> left(n, 0);

    //We have to find the previous smallest element.
    for(int i = 0; i < n; i++){
        while(!st.empty() && heights[i] <= heights[st.top()] ){
            st.pop();
        }
        if(st.empty()){
            left[i] = -1;
        }else{
            left[i] = st.top();
        }
        st.push(i);
    }   

    //To calculate the maxArea. 
    //We need to get the currentArea of the rectangle. 
    //We know area of rectangle is height * width.

    int maxArea = 0;
    for(int i = 0; i < n; i++){

        int width = right[i] - left[i] - 1;

        int currArea = heights[i] * width;

        maxArea = max(currArea, maxArea); 
    }

    return maxArea;

}
 
int main()
{

    vector<int> heights = {7,1,7,2,2,4};

    int ans = largestRectangleArea(heights);

    cout << ans;

    return 0;
}