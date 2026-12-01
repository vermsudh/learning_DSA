/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        //We have to swap the pairs in the LL. 
        //Take the example 1.

        //We have know that a pair consist of 2 nodes. 
        // if we have even number of nodes. then we will have all the pairs to swap. 
        //However, if we have odd numbers of nodes. then there will be one node which wont be able to find a pair which we would have the leave as it is. 
        //Base condition:
        // when we have no nodes and only one node. In that case, we will just return the head. 

        if(head == nullptr  || head -> next == nullptr) return head; // head -> next == nullptr will take care of odd number of nodes. 
        //Example: we have head : [1 -> 2 -> 3]. In this case, 1 and 2 can get swap. Now, we wont find pair for Node 3 so 
 
        //We can solve this question using 2 pointers approach where we have to update the pointers and the estbalish a new connection

        ListNode* first = head;
        ListNode* second = head -> next;
        ListNode* prev = nullptr;

        // head :       4      ->     7       ->       2    ->       9
        //    prev    first.       second          third

        while(first != nullptr && second != nullptr){
            //We will dry run the conditions to put the condition inside the while loop. 
            
            // head :       4      ->     7       ->       2    ->       9
            //    prev    first.       second          third
            //These are the connections that we have right now. 

            //We also have to make sure that we presever the Node 3 which is going to be third. 

            ListNode* third = second -> next;

            //We know that we have to point Node 7 to Node 4. 

            second -> next = first;

            //Now, we have to point first to third. 

            first -> next = third;
            
            //We will have to move prev. The prev should point to second which is going to be new head. 
            //prev -> next = second;
            //we would need to skip this condition when we are first iterating over the loop as if we update prev, then we will loose our head. 
            //We will only move this when our prev is not nullptr. 
            if(prev != nullptr){
                prev -> next = second;
            }else{  
                //During first iteration, we have to assign the head to second.
                head = second; //which is node 7.
            }

            //New connections: 
            // head :       7      ->     4       ->       2      ->       9       -> nullptr
            //    prev    first.        second            third
            
            //Now we have to move the pointers. first, second and third. 

            first = third;
            second = third -> next;
            //Next iteration: 
            // head :       7      ->     4       ->       2      ->       9.         -> nullptr
            //                              prev          first.        second            third

            //Next iteration: 
            // head :       7      ->     4       ->       2      ->       9.         -> nullptr
            //                                                              prev          first.        second            third

            if(third != nullptr){

                second = third -> next; // if our third is not nullptr, then only there is a point to update the third to the node after second. Otherwise 
                
            }else{
                second = nullptr; // we have to make second as nullptr to end the loop. 
            }   

            //In order to end the loop, we know that if our first becomes nullptr or second becomes nullptr in any case, we will have to stop the loop as we wont find valid pairs.

        }
        //Since second is the new head which is Node 7. The while loop will swap the pairs and we would have to return the head. 
        return head;
    }
};


