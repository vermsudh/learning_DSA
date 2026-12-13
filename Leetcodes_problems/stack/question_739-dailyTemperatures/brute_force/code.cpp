#include<iostream>
#include<vector>
using namespace std;

vector<int> dailyTemperatures(vector<int>& temp) {
    //  #Attempt 1 
    //     Brute force approach. Using nested loop.

    vector<int> ans;
    
    for(int i = 0 ; i < temp.size(); i++){
        int count = 0;
        for(int j =  i + 1; j < temp.size(); j++){
            if(temp[i] < temp[j]){
                count = j - i;
                break;
            }
        }
        ans.push_back(count); //keep the track of the count 
    }
    
    return ans;
}
 
int main()
{

    vector<int> temperatures = {73,74,75,71,69,72,76,73};

    vector<int> ans = dailyTemperatures(temperatures);

    for(int val : ans){
        cout << val << " ";
    }
    cout << endl;

    return 0;
}