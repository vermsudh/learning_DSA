#include<iostream>
#include<vector>
using namespace std;

//Question:
// Given a circular integer array nums (i.e., the next element of nums[nums.length - 1] is nums[0]), return the next greater number for every element in nums.

// The next greater number of a number x is the first greater number to its traversing-order next in the array, which means you could search circularly to find its next greater number. If it doesn't exist, return -1 for this number.

 

// Example 1:

// Input: nums = [1,2,1]
// Output: [2,-1,2]
// Explanation: The first 1's next greater number is 2; 
// The number 2 can't find next greater number. 
// The second 1's next greater number needs to search circularly, which is also 2.
// Example 2:

// Input: nums = [1,2,3,4,3]
// Output: [2,3,4,-1,4]

vector<int> nextGreaterElements(vector<int>& nums) {
    //We have to find the next Greater element.

    //Lets write a logic to find the nextGreaterElement first. 
    int n = nums.size();

    vector<int> ans(n, 0);

    //Now, we have to use stack in order to solve this question in linear TC and SC. 
    stack<int> st;

    //In this question, we would have to create a virtual vector of same size as the nums and we are going to iterate over the same 
    //element. As we have to move through the array in a circular manner. 

    //So, we are going to make i = 2n 
    // nums = 1,2,3,4,3 | 1,2,3,4,3

    //Now if we iterate once to find the next greater number it is going to be.

    //ans : 2,3,4,-1,-1
    //But if we have to find the next Greater again, it would be ans : ans : 2, 3, 4, -1, 4
    //We were able to find the nextGreater of 3 at last index because we are iterating over the array again virtually by iterating twice.


    //Now, we know that we can iterarte from 2n which is 10 to 1 for this example.
    //But can we assign values those index like 6, 7, 8, 9, 10 which does not exists as it is execding the size of the actual arrray.
    //So in this case, we would have to make sure that we re assign the right next Greater Element to the right index. 
    //For that we can we can just find the moudulas : i%n which will tell us the best 
    

    for(int i = 2 * n; i >= 0; i--){
        //Now we have to store always a greater number. If we encounter any smaller element. We would have to remove 
        //it from the stack and add current element in the stack if it is greater than the top of the stack.
        
        while(!st.empty() && nums[i%n] >= st.top()){
            st.pop();
        }
        
        if(st.empty()){
            ans[i%n] = -1;
        }else{
            //Now we have to add those element which are stored on the top of the stack;
            ans[i%n] = st.top();
        }
        //Now we have to add the first value in the stack which is -1 as the next greater of the last element will always be -1.

        st.push(nums[i%n]);

    }

    return ans;
    
}
 
int main()
{

    vector<int> nums = {1,2,3,4,3};
    vector<int> ans = nextGreaterElements(nums);

    for(int val : ans){
        cout << val << " ";
    }

    return 0;
}