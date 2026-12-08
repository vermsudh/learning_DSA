#include<iostream>
#include<stack>
#include<string>
using namespace std;

bool isValid(string str) {
    //we would have to use stacks to solve this question. 

    //Suppose we have a list of s = '([{}])' and "[(])"

    //Lets create a stack that we are going to use. 
    stack<char> st;

    //Lets iterateve over the string str by each characters. 
    for(int i = 0; i < str.length(); i++){

        //There are two corner cases. 
        // 1) What if we are not able to find the pairs. In that case, we will be left 
        // with some char in the stack. In that case, we would have to return false as the pair 
        // does not exists. 

        // 2) What if we have a opening bracket coming after a pair. 
        // For example : s = '( ) }' 
        

        //Now, we are going to insert the opening brackets which is (, {, [
        if(str[i] == '(' || str[i] == '[' || str[i] == '{'){
            //insert these opening brackets in the stack. 
            st.push(str[i]);
        }
        else{
            //Now we are going to check afte storing all the opening brackets. 
            //s          ([{}])
            //The top of the this current stack would be  '{'
            //So, its closing bracket could be after this bracket only. 
            //We are going to check if this top of the stack and we have a closing bracket or not. 

            //If we have opening bracket again, then the it will get added in the stack. 

            if(st.size() == 0){// In this case, if stack becomes 0 before iterating over all the characters
                return false;
            }

            if((st.top() == '(' && str[i] == ')') ||
               (st.top() == '[' && str[i] == ']') || 
               (st.top() == '{' && str[i] == '}')
            ){
                //pop it from the stack the moment we find their pair. 
                st.pop();
            }else{
                return false;
            }
        }
    }
    //At last we are going to return true or false. 
    return st.size() == 0;
}
 
int main()
{

    string s = "([{}])";

    cout << isValid(s) << endl;

    return 0;
}