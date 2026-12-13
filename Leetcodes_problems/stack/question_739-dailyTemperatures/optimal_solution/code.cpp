#include<iostream>
#include<vector>
#include<stack>
using namespace std;

vector<int> dailyTemperatures(vector<int>& temp) {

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