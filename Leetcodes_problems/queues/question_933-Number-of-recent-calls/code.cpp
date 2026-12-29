#include<iostream>
#include<queue>
using namespace std;

class RecentCounter{

    queue<int> q;

public:
    RecentCounter(){}

    int ping(int t) {
        //We are going to push the t inside the queue. 
        q.push(t);

        //Now we have to keep popping those timeframe when the first element cannnot be included inside the queue. 

        //Suppose we have 1 already inside the queue. Now we push 100. We will check if 100 - 3000 => -2900 How many t can exist between 100 to -2900? It would be 1 and 100.
        //SO the we have to add this t inside the q. 

        //Now when we insert 3002. 
        // 3002 - 3000 is 2. 
        //How many t can exist. between 2 to 3000? 
        //Now 1 cannot come since it is lesser than the current differece. 1 < 2. So we pop out 1 form the queue. 
        //We are left with q = 100, 3001 and 3002. 

        int diff = t - 3000;

        while(q.size() > 0 && q.front() < diff){
            q.pop();
        }
        
        //Since we have to return number of the t which is possible. 
        //We are going to return the size of the queue itself since it will store 
        //everything as we have defined it outside the public parameter. 
        //It is a part of a class but not inside the constructor so it will carry the previous records too.

        return q.size();
    }
};
 
int main()
{
    RecentCounter rc;

    cout << rc.ping(1) << endl;     // Output: 1
    cout << rc.ping(100) << endl;   // Output: 2
    cout << rc.ping(3001) << endl;  // Output: 3
    cout << rc.ping(3002) << endl;  // Output: 3 (1 is popped since 1 < 3002 - 3000)


    return 0;
}