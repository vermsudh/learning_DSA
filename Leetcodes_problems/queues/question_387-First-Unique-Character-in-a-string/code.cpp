#include<iostream>
#include<string>
#include<unordered_map>
#include<string>
using namespace std;

int firstUniqChar(string s) {
    unordered_map<char, int> m;
    queue<int> q;


    for(int i = 0; i < s.length(); i++){
        if(m.find(s[i]) == m.end()){
            q.push(i);
        }

        m[s[i]] ++; 

        while(q.size() > 0 && m[s[q.front()]] > 1){
            q.pop();
        }
    }
    return q.empty() ? -1 : q.front();
}
 
int main()
{

    string s = "level";

    int ans = firstUniqChar(s);

    cout << "The index of first non-repeating character is : " << ans << endl;


    return 0;
}