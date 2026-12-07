# LeetCode 92 --- Reverse Linked List II

**Language:** C++\
**Approach:** Three cases with iterative sublist reversal\
**Core pattern:** Reverse links with `prev`, `next`, and `tempLeft`,
then reconnect the reversed section.

------------------------------------------------------------------------

## 1. Problem understanding

Given the head of a singly linked list and two 1-indexed positions,
`left` and `right`, reverse the nodes from `left` through `right`,
inclusive. Nodes outside this range stay in their original order.

Example:

``` text
Input:  1 -> 2 -> 3 -> 4 -> 5
left = 2, right = 4

Output: 1 -> 4 -> 3 -> 2 -> 5
```

Only the selected sublist `2 -> 3 -> 4` is reversed.

## 2. The reversal pattern

The reversal itself is the same pointer technique used in **LeetCode 206
--- Reverse Linked List**.

For each node:

1.  Save the node after the current node in `next`.
2.  Reverse the current link so `curr->next` points to `prev`.
3.  Move `prev` to the current node.
4.  Move the current pointer to the saved `next`.

``` cpp
next = curr->next;
curr->next = prev;
prev = curr;
curr = next;
```

Pointer trace:

``` text
Start:
prev = nullptr

1 -> 2 -> 3 -> nullptr
^
curr

After processing node 1:
nullptr <- 1       2 -> 3 -> nullptr
         ^         ^
        prev      curr

After processing node 2:
nullptr <- 1 <- 2       3 -> nullptr
               ^        ^
              prev     curr
```

**Important:** Save `curr->next` before changing it. Otherwise, you can
lose access to the unprocessed part of the list.

## 3. Locate the left and right boundary nodes

Positions are 1-indexed. Both counters start at `1` because both
pointers initially point to the first node.

``` cpp
ListNode* tempLeft = head;
ListNode* tempRight = head;

int countLeft = 1;
int countRight = 1;

while(countLeft < left) {
    countLeft++;
    tempLeft = tempLeft->next;
}

while(countRight < right) {
    countRight++;
    tempRight = tempRight->next;
}
```

For `left = 2` and `right = 4`:

``` text
Position:  1    2    3    4    5
           |    |    |    |    |
List:      1 -> 2 -> 3 -> 4 -> 5 -> nullptr
                ^         ^
             tempLeft  tempRight
```

-   `tempLeft` points to the first node to reverse.
-   `tempRight` points to the last node to reverse.

## 4. Case 1 --- The reversal starts at the head

Example:

``` text
Input:  1 -> 2 -> 3 -> 4 -> 5 -> nullptr
left = 1, right = 3

Output: 3 -> 2 -> 1 -> 4 -> 5 -> nullptr
```

Preserve the node immediately after `tempRight`:

``` cpp
ListNode* nextNodeAfterTempRight = tempRight->next;
```

Here, `nextNodeAfterTempRight` points to node `4`.

``` text
1 -> 2 -> 3       4 -> 5 -> nullptr
          |       ^
       tempRight  nextNodeAfterTempRight
```

Reverse from `tempLeft` until it reaches `nextNodeAfterTempRight`:

``` cpp
while(tempLeft != nextNodeAfterTempRight) {
    next = tempLeft->next;
    tempLeft->next = prev;

    prev = tempLeft;
    tempLeft = next;
}
```

After the loop:

``` text
nullptr <- 1 <- 2 <- 3       4 -> 5 -> nullptr
                         ^
                        prev

tempLeft also points to node 4.
```

-   `prev` points to node `3`, the new head.
-   The original `head` still points to node `1`, now the tail.
-   Node `4` is the untouched remainder.

Reconnect the original head (node `1`) to node `4`:

``` cpp
tempLeft = head;
tempLeft->next = nextNodeAfterTempRight;

return prev;
```

Final list:

``` text
3 -> 2 -> 1 -> 4 -> 5 -> nullptr
^         ^
new head  original head, now tail
```

**Why return `prev`?** The original head is no longer the first node.
`prev` points to the new head of the complete list.

## 5. Case 2 --- The reversal ends at the tail

Example:

``` text
Input:  1 -> 2 -> 3 -> 4 -> 5 -> nullptr
left = 3, right = 5

Output: 1 -> 2 -> 5 -> 4 -> 3 -> nullptr
```

Find and preserve the node immediately before `tempLeft`:

``` cpp
ListNode* nodeBeforeTempLeft = head;

while(nodeBeforeTempLeft->next != tempLeft) {
    nodeBeforeTempLeft = nodeBeforeTempLeft->next;
}
```

Preserve the original left node too:

``` cpp
ListNode* originalLeft = tempLeft;
```

During reversal, `tempLeft` moves forward and eventually becomes
`nullptr`. The original left node becomes the new tail, so preserve its
address.

Reverse until `tempLeft` becomes `nullptr`:

``` cpp
while(tempLeft != nullptr) {
    next = tempLeft->next;
    tempLeft->next = prev;

    prev = tempLeft;
    tempLeft = next;
}
```

After reversal:

``` text
1 -> 2       5 -> 4 -> 3 -> nullptr
     ^        ^         ^
     |       prev    originalLeft
nodeBefore
```

Reconnect:

``` cpp
nodeBeforeTempLeft->next = prev;
originalLeft->next = nullptr;

return head;
```

Final list:

``` text
1 -> 2 -> 5 -> 4 -> 3 -> nullptr
     |    ^         |
     |    |         originalLeft
nodeBeforeTempLeft prev
```

-   `nodeBeforeTempLeft->next = prev` connects node `2` to node `5`.
-   `originalLeft->next = nullptr` makes node `3` the new tail.
-   The original head remains unchanged, so return `head`.

## 6. Case 3 --- The reversal is in the middle

Example:

``` text
Input:  1 -> 2 -> 3 -> 4 -> 5 -> nullptr
left = 2, right = 4

Output: 1 -> 4 -> 3 -> 2 -> 5 -> nullptr
```

This case needs two reconnections:

1.  The node before the selected section must point to the new head of
    the reversed section.
2.  The original left node (now the tail) must point to the node after
    the selected section.

Preserve the node after `tempRight`:

``` cpp
ListNode* nextNodeAfterTempRight = tempRight->next;
```

Find the node before `tempLeft`:

``` cpp
ListNode* nodeBeforeTempLeft = head;

while(nodeBeforeTempLeft->next != tempLeft) {
    nodeBeforeTempLeft = nodeBeforeTempLeft->next;
}
```

Preserve the original left node:

``` cpp
ListNode* originalLeft = tempLeft;
```

Reverse the selected section, stopping at `nextNodeAfterTempRight`:

``` cpp
while(tempLeft != nextNodeAfterTempRight) {
    next = tempLeft->next;
    tempLeft->next = prev;

    prev = tempLeft;
    tempLeft = next;
}
```

After reversal:

``` text
1 -> 2       4 -> 3 -> 2       5 -> nullptr
     ^        ^         ^       ^
     |       prev   originalLeft |
nodeBefore                    nextNodeAfter
tempLeft                      TempRight
```

Reconnect both sides:

``` cpp
originalLeft->next = nextNodeAfterTempRight;
nodeBeforeTempLeft->next = prev;
```

Final list:

``` text
1 -> 4 -> 3 -> 2 -> 5 -> nullptr
     ^         ^    ^
     |         |    |
    prev  originalLeft
nodeBeforeTempLeft
```

**Important:** Do not use `tempLeft` to reconnect the original left node
after the loop. At that point, `tempLeft` has advanced to the node after
the reversed section. Preserve the original left node in `originalLeft`
before reversing.

## 7. Complete C++ solution --- Three-case approach

This is the complete implementation using the approach developed in this
walkthrough.

``` cpp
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

class Solution {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {

        // STEP 1: BASE CASES
        // Empty list, one-node list, or a range with one position.
        if(head == nullptr || head->next == nullptr || left == right) {
            return head;
        }

        // STEP 2: LOCATE LEFT AND RIGHT
        ListNode* tempLeft = head;
        ListNode* tempRight = head;

        int countLeft = 1;
        int countRight = 1;

        // Move tempLeft to position left.
        while(countLeft < left) {
            countLeft++;
            tempLeft = tempLeft->next;
        }

        // Move tempRight to position right.
        while(countRight < right) {
            countRight++;
            tempRight = tempRight->next;
        }

        // STEP 3: REVERSAL POINTERS
        ListNode* next;
        ListNode* prev = nullptr;

        // CASE 1: LEFT IS AT THE HEAD
        if(tempLeft == head) {

            // Preserve the node after the right boundary.
            ListNode* nextNodeAfterTempRight = tempRight->next;

            // Reverse the selected section.
            while(tempLeft != nextNodeAfterTempRight) {
                next = tempLeft->next;
                tempLeft->next = prev;

                prev = tempLeft;
                tempLeft = next;
            }

            // Original head becomes the tail.
            tempLeft = head;
            tempLeft->next = nextNodeAfterTempRight;

            // prev is the new head.
            return prev;
        }

        // CASE 2: RIGHT IS AT THE TAIL
        else if(tempRight->next == nullptr) {

            // Find the node before the left boundary.
            ListNode* nodeBeforeTempLeft = head;

            while(nodeBeforeTempLeft->next != tempLeft) {
                nodeBeforeTempLeft = nodeBeforeTempLeft->next;
            }

            // Preserve the original left node.
            ListNode* originalLeft = tempLeft;

            // Reverse until the end of the list.
            while(tempLeft != nullptr) {
                next = tempLeft->next;
                tempLeft->next = prev;

                prev = tempLeft;
                tempLeft = next;
            }

            // Connect the previous section to the new head.
            nodeBeforeTempLeft->next = prev;

            // Original left node becomes the new tail.
            originalLeft->next = nullptr;

            return head;
        }

        // CASE 3: LEFT AND RIGHT ARE IN THE MIDDLE
        else {

            // Preserve the node after the right boundary.
            ListNode* nextNodeAfterTempRight = tempRight->next;

            // Find the node before the left boundary.
            ListNode* nodeBeforeTempLeft = head;

            while(nodeBeforeTempLeft->next != tempLeft) {
                nodeBeforeTempLeft = nodeBeforeTempLeft->next;
            }

            // Preserve the original left node.
            ListNode* originalLeft = tempLeft;

            // Reverse the selected section.
            while(tempLeft != nextNodeAfterTempRight) {
                next = tempLeft->next;
                tempLeft->next = prev;

                prev = tempLeft;
                tempLeft = next;
            }

            // Original left node is now the tail.
            // Connect it to the untouched remainder.
            originalLeft->next = nextNodeAfterTempRight;

            // Connect the previous section to the new head.
            nodeBeforeTempLeft->next = prev;

            return head;
        }
    }
};
```

## 8. Edge cases to test

  Input list        left   right Expected result
  --------------- ------ ------- -----------------
  `[]`               ---     --- `[]`
  `[1]`                1       1 `[1]`
  `[1,2]`              1       2 `[2,1]`
  `[1,2,3]`            2       3 `[1,3,2]`
  `[1,2,3,4,5]`        1       3 `[3,2,1,4,5]`
  `[1,2,3,4,5]`        2       4 `[1,4,3,2,5]`
  `[1,2,3,4,5]`        3       5 `[1,2,5,4,3]`
  `[1,2,3,4,5]`        1       5 `[5,4,3,2,1]`
  `[1,2,3,4,5]`        3       3 `[1,2,3,4,5]`

## 9. Complexity analysis

Let `n` be the total number of nodes.

  Operation                       Time
  ----------------------------- ------
  Locate `tempLeft`               O(n)
  Locate `tempRight`              O(n)
  Find node before `tempLeft`     O(n)
  Reverse selected section        O(n)
  Reconnect pointers              O(1)

**Overall time complexity:** `O(n)`\
**Auxiliary space complexity:** `O(1)`

Only a fixed number of pointers are used. No additional array, stack, or
map is created.

## 10. Key takeaways

1.  The reversal operation is the same as **LC 206 --- Reverse Linked
    List**.
2.  Always save the next node before changing the current node's link.
3.  The original first node of the reversed section becomes its tail.
4.  Preserve the node after the right boundary before reversing.
5.  Preserve the node before the left boundary when reversal does not
    start at the head.
6.  The head case returns `prev` because the head changes.
7.  The middle and tail cases return the original `head`.
8.  Reconnection is separate from reversal. Complete the reversal first,
    then reconnect the untouched sections.

**Main lesson:** A linked-list sublist reversal is the familiar reversal
process plus careful boundary preservation and reconnection.
