#include<iostream>
#include<deque>
using namespace std;

void print(deque<int> d1){
    while(!d1.empty()){
        cout << d1.front() << " ";
        d1.pop_front();
    }
}
 
int main()
{

    deque<int> d1;


    d1.push_back(1);
    d1.push_back(2);
    d1.push_back(3);
    d1.push_back(4);

    

    d1.push_front(5);
    d1.push_front(6);
    d1.push_front(7);

    print(d1);

    return 0;
}