#include<iostream>
#include<vector>
using namespace std;

int getCelebrity(vector<vector<int>>arr){
    int n = arr.size();

    int i = 0; 
    int j = n-1; 

    //Elimate only those rows which might not be a celebrity
    while(i < j){

        if(arr[i][j] == 1){
            i++;
        }else{
            j--;
        }
    }
    // Step 2: Verify the single surviving candidate
    int celebrity = i;

    for(int i = 0; i < n; i++){
        if(i != celebrity && (arr[celebrity][i] == 1 || arr[i][celebrity] == 0)){
            return -1;
        }
    }

    return celebrity;

}
 
int main()
{
    vector<vector<int>> arr ={{0, 1, 0},
                              {0, 0, 0},
                              {0, 1, 0}
                             };

    int ans = getCelebrity(arr);

    cout << "The celebrity is Person:  " << ans << endl;

    return 0;
}