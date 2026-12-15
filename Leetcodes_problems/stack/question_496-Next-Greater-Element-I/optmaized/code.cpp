#include<iostream>
#include<vector>
using namespace std;
 
vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        
        //1) we are going to find the next Greater from nums2 
        //2) Store the key and value in the hashmap using onordered_map where
            // key : element of nums 2.
            // value : greater number in nums 2.
        //3) We are going to check if we can find nums1 as the key. 
        //If yes, then we will store the values inside the vector ans and return it.

        //-----------------------------------------------------------
        //lets find the next greater in nums2 first.

        //Lets run a backwards loop. 
        int n = nums2.size();

        //Lets create a hashmap to store the key and values inside it. 
        unordered_map<int, int> m;

        //lets create a stack as well.
        stack<int> st;

        //Lets create a stack to find the next greater using monotronic stack approach

        for(int i = n - 1; i >= 0; i--){

            //We would need another loop to pop those values from the stack if 
            //they are not bigger than the current value stored. As we need always
            // a greter next stored on the top of the stack.
            while(st.size() > 0 && nums2[i] >= st.top()){
                //deleting those values if our nums[i] becomes greater than st.top.
                //As we move down the code of lines. We will push this current nums2[i] on the top of the stack.
                st.pop();
            }


            //Since we are running the loop backwards. 

            //We know that the first element which is 2 if we take example 1. 
            //It is always going to be false as there is no value after 2.

            if(st.empty()){
                m[nums2[i]] = -1; // this will store {2, -1} in the map first.
            }else{
                m[nums2[i]] = st.top();
            }

            //lets push the nums2[i] in the stack first. 
            st.push(nums2[i]);
        }

        //Now, we have the mapping of the key and value inside the map.
        //We just need to compare these values with nums1.
        //If nums1[i] matches with any of the key. We would need to store the ans inside the vector. 

        //Lets create a vector. 
        vector<int> ans;

        //Lets run a forward loop inside the nums1 since we going to find key and its value. This operation would be O(1).

        for(int i = 0; i < nums1.size(); i++){
            //Now inside the loop. We are going to iterate over each numbers and check if that element exists inside the 
            if(m.find(nums1[i]) != m.end()){
                ans.push_back(m[nums1[i]]);
            }
        }

        return ans;
    }

    

int main()
{
    vector<int> nums1 = {4,1,2};

    vector<int> nums2 = {1,3,4,2};

    vector<int> ans = nextGreaterElement(nums1, nums2); 

    for(int i : ans){
        cout << i << " ";
    }
    cout << endl;

    return 0;

}