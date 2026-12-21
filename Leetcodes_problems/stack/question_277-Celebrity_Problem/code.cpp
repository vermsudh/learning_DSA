#include<iostream>
#include<vector>
using namespace std;

int getCelebrity(vector<vector<int>> arr){
    int n = arr.size();

    stack<int> st;

    for(int i = 0; i < n; i++){
        //Push all the index values in the stack.
        st.push(i);
    }

    //
    while(st.size() > 1){
        
        int i = st.top();
        st.pop();

        int j = st.top();
        st.pop();

        if(arr[i][j] == 0){
            st.push(i);
        }else{
            st.push(j);
        }
    }

    int celebrity = st.top();

    for(int i = 0; i < n; i++){
        if((i != celebrity) && arr[i][celebrity] == 0 || arr[celebrity][i] == 1){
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

    cout << "The celebrity is  " << ans << endl;

    return 0;
}