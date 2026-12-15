#include<iostream>
#include<vector>
using namespace std;

vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {

    //stack will be used to store the prev greater number. 
    stack<int> st;

    //We will run a backwards loop as it will be easy for use to handle the edge cases. 
    int n = nums2.size();

    vector<int> ans;

    unordered_map<int, int > m;


    for(int i = 0; i < n; i++){
        for(int j = i + 1; j < n; j++){
            if(nums2[i] < nums2[j]){
                m[nums2[i]] = nums2[j];
                break;
            }
        }
    }

    //Now we have stored the mapping of nums2.

    for(int i = 0; i < nums1.size(); i++){
        if(m.find(nums1[i]) != m.end()){
            ans.push_back(m[nums1[i]]);
        }else{
            ans.push_back(-1);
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