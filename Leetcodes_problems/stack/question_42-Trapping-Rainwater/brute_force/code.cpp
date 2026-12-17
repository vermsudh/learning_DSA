#include<iostream>
#include<vector>
using namespace std;

int trapRainWater(vector<int>& nums){
    //We have to come up with a solution.

    //How to calculate the boundaries of the left and right? 
    
    //We need to store our ans in a variable. 
    int ans = 0;

    //Now, how to know what would be the boundary to store the water
    //at a particular index? 

    //Imagine we have to caculate what water could be stored at index 1? 
    //We know the height at index 1 is 2. 

    //Its leftMax boundary is at index 0 which is height 4. 
    // Its RightMax Boundary is at Index 5 which has a height of 5. 
    
    //We can calculate the no of units that can we stored at index 1 would be
    //by this formlula. 

    //StoredWater = min(leftMax, rightMax) - height[i];

    // =============================================
    //This will give us the storedWater information.

    //Now, how to calculate this using nested loop? 

    
    //Lets write the loop first. 

    int n = nums.size();

    int leftMax = nums[0];

    for(int i = 0; i < n; i++){
        //The outer loop will help us to find the leftMax.
        leftMax = max(leftMax, nums[i]);

        int rightMax = nums[i];
        for(int j = i + 1; j < n; j++){
            //we know that the first i boundary will never stored any water 
            //as the water will spill.
            //So we would have to start from the next boundary.
            
            //The inner loop will help us to find the rightMax
            rightMax = max(nums[j], rightMax);

        }
        ans += min(leftMax, rightMax) - nums[i];
    }

    return ans;
}
 
int main()
{
    // index :        0. 1  2.  3. 4  5
    vector<int> arr = {4, 2, 0, 3, 2, 5};

    int ans = trapRainWater(arr);

    cout << ans;

    return 0;
}