
#include<iostream>
#include<vector>
using namespace std;
 

class Solution {
public:
    int calPoints(vector<string>& operations) {
        // Lets write down the things that we understand from this question. 

        //1) When we see a int val, we have to add that into the vector. 
        //2) if we have see a '+' sign, that means we have to add all the elements, and form next element of the vector. 
        //3) 'D' doubles the current score. 
        //4) 'C' deleted the previous score

        //Lets create a stack first of all to store the scores. 
        stack<int> score;

        //Lets iterate over the operations vector. 

        for(string op : operations){
            //if we have an element which is integer. We are going to add that into the stack. 
            // it is an int value, then add that value in the stack. 
            
            if(isdigit(op[0]) || op[0] == '-'){

                int num = stoi(op);
                score.push(num);

            }
            else if(op == "+"){
                //add all numbers. We might need a loop.
                //Then add that sum into the stack which will stay on the top.

                //Add that sum into the stack.

                //For this, we would have to access the top, and the pop the top, After this need to access

                if(score.size() < 2){
                    cout << "We do not have a second value to add";
                    continue;
                }

                int firstNum = score.top();

                score.pop(); // remove this

                int secondNum = score.top();

                //Now get the sum.
                int sum = firstNum + secondNum;

                score.push(firstNum);

                score.push(sum); // the last value 
            }
            else if(op == "D"){
                //multiply the last value added on the top of the stack by 2.

                //Since we have to multiply the top element and push a new score into the stack. 
                int doubleScore = score.top() * 2; 

                score.push(doubleScore); // the last value 

            }else if(op == "C"){
                //pop the last value from the stack. 
                score.pop(); // the last value 
            }
        }

        //Once we have values stored inside the stack. We can run a loop to get the sum.
        int sum = 0;
        while(!score.empty()){
            sum += score.top();
            score.pop();
        }

        //At last, we have to return the sum of of all elements which is going to be int value.
        return sum;
    }
};

int main()
{
    return 0;
}