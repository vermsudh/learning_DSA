#include<iostream>
#include<vector>
using namespace std;

int trapRainWater(vector<int>& height){
    int ans = 0, n = height.size();
    //We have to use two vectors to store the leftMax and the rightMax.

    vector<int> rightMax(n, 0);
    vector<int> leftMax(n, 0);

    //We have create two vectors of the same same size as the ht of the vector height

    //Now, we have to keep storing the leftMax and rightMax in the vector.

    //Lets take the base value to compare for each value and store the max
    // on each indices.

    rightMax[n - 1] = height[n -1];
    leftMax[0] = height[0];

    //Lets store the values inside the vector now using for loops.

    //The left Max value can be stored using forward for loop.

    for(int i = 1; i < n; i++){ // We have to start from 1 as we have taken the 0 the index val
        leftMax[i] = max(height[i], leftMax[i - 1]);
    }
    //leftMAx = {4, 4, 4, 4, 4, 5};

    for(int i = n - 2; i >= 0; i--){
        rightMax[i] = max(height[i], rightMax[i + 1]);
    }
    //rigthMax = {5, 5, 5, 5, 5, 5}

    //Now we have stored the values inside the vector.

    //Now we can calculate the trapped water using the boundaries that we have.

    for(int i = 0; i < n; i++){
        ans += min(rightMax[i], leftMax[i]) - height[i];
    }

    return ans;
}
 
int main()
{
    // index :        0. 1  2.  3. 4  5
    vector<int> height = {4, 2, 0, 3, 2, 5};

    int ans = trapRainWater(height);

    cout << ans;

    return 0;
}