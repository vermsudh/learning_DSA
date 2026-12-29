#include<iostream>
#include<vector>
#include <climits>   // Required for INT_MIN
#include <algorithm> // Required for std::max
using namespace std;

vector<int> maxSlidingWindow(vector<int>& nums, int k) {
    //We have to return the max of each window inside a vector <int> ans
    vector<int> ans;

    //Brute force approach : find the max of each window and store it inside the ans vec
    //tor using nested loop which will take O(n * k) TC and O(1)SC. 

    int n = nums.size();

    if(n == 0 || k ==0) return ans;

    for(int i = 0; i <= n - k; i++){
        //initlize a variable with a most minimum value that we are going to compare with
        //each element of the current window.  
        int currentMax = INT_MIN;
        for(int j = i; j < i + k; j++){ // this will collect all the possible sub-arrays
            currentMax = max(currentMax, nums[j]);
        }
        ans.push_back(currentMax);
    }

    return ans;
}
 
int main()
{
    vector<int> nums = {1,2,1,0,4,2,6};
    int k = 3;

    vector<int> ans = maxSlidingWindow(nums, k);

    for(int i : ans){
        cout << i << " ";
    }

    return 0;
}