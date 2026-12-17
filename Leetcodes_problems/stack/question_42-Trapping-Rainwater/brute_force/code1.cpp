#include<iostream>
#include<vector>
using namespace std;

//TC : O(n ^ 2) and SC : O(1)
int trapRainWater(vector<int>& nums){ 
    int n = nums.size();

    int leftMax = nums[0];

    int ans = 0;

    for(int i = 0; i < n; i++){
        leftMax = max(leftMax, nums[i]);

        int rightMax = nums[i];

        for(int j = i + 1; j< n; j++){
            rightMax = max(rightMax, nums[j]);
        }
        //Now we have the rightMax and leftMax. 
        //We can calculate the rainwater trapped by the i'th index by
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