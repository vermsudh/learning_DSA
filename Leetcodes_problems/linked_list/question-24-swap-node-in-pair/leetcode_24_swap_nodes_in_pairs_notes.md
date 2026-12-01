# LeetCode 24 --- Swap Nodes in Pairs

## 1. Problem understanding

Swap every two adjacent nodes in a singly linked list by changing the
links, not by swapping the stored values.

Example:

``` text
Input:  1 -> 2 -> 3 -> 4 -> nullptr
Output: 2 -> 1 -> 4 -> 3 -> nullptr
```

If one node remains without a partner, leave it unchanged:

``` text
Input:  1 -> 2 -> 3 -> 4 -> 5 -> nullptr
Output: 2 -> 1 -> 4 -> 3 -> 5 -> nullptr
```

## 2. The pointer approach

We use four pointers:

  Pointer    Responsibility
  ---------- ----------------------------------------------------
  `prev`     Node immediately before the current pair
  `first`    First node in the current pair
  `second`   Second node in the current pair
  `third`    Temporarily stores the node after the current pair

Initially:

``` text
first
  |
  v
  1 -> 2 -> 3 -> 4 -> nullptr
       ^
       |
     second

prev = nullptr
```

There is no actual node before the head in this implementation, so
`prev` starts as `nullptr`. Some tutorials draw an imaginary dummy node
before the head, but this code does not create one. Instead, it updates
`head` when `prev` is null.

## 3. Base case

``` cpp
if (head == nullptr || head->next == nullptr) return head;
```

-   An empty list has nothing to swap.
-   A list with one node has no complete pair.

## 4. Initialize the pointers

``` cpp
ListNode* first = head;
ListNode* second = head->next;
ListNode* prev = nullptr;
```

For `1 -> 2 -> 3 -> 4`, `first` points to 1, `second` points to 2, and
`prev` is null.

## 5. Swap the current pair

Before changing links:

``` text
first       second
  |            |
  v            v
  1   ->       2   ->   3   ->   4   -> nullptr
```

### Step 1: Preserve the remaining list

``` cpp
ListNode* third = second->next;
```

`third` now points to node 3. Save this address before changing links,
or you could lose access to the remaining list.

### Step 2: Reverse the pair's link

``` cpp
second->next = first;
```

Now node 2 points to node 1.

### Step 3: Connect the original first node to the remaining list

``` cpp
first->next = third;
```

The local chain is now:

``` text
2 -> 1 -> 3 -> 4 -> nullptr
```

### Step 4: Connect the previous part to this swapped pair

``` cpp
if (prev != nullptr) {
    prev->next = second;
} else {
    head = second;
}
```

-   For the first pair, `prev` is null, so update `head` to node 2.
-   For later pairs, connect the previous pair's tail to the new head of
    this pair.

After the first swap:

``` text
head
 |
 v
2 -> 1 -> 3 -> 4 -> nullptr
     ^
     |
    prev (after the pointer update)
```

The original `first` (node 1) is now the tail of the swapped pair.
Therefore, `prev` must move to node 1.

## 6. Move to the next pair

``` cpp
prev = first;
first = third;

if (third != nullptr) {
    second = third->next;
} else {
    second = nullptr;
}
```

Why these updates?

-   `prev = first`: the original first node is now the tail of the
    swapped pair.
-   `first = third`: the node after the pair starts the next pair.
-   `second = third->next`: the node after that is the second node of
    the next pair.
-   If `third` is null, there is no next pair, so set `second` to null.

For the example, the pointers become:

``` text
head -> 2 -> 1 -> 3 -> 4 -> nullptr
            ^    ^    ^
            |    |    |
           prev first second
```

## 7. Loop condition

``` cpp
while (first != nullptr && second != nullptr)
```

The pointers are advanced together so that they identify the two nodes
in the next pair. If either is null, there is no complete pair to swap.

For `1 -> 2 -> 3 -> nullptr`, after swapping 1 and 2, `first` points to
node 3 while `second` becomes null. The loop stops and node 3 remains
untouched.

## 8. Complete implementation

``` cpp
class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        // Empty list or only one node.
        if (head == nullptr || head->next == nullptr) return head;

        ListNode* first = head;
        ListNode* second = head->next;
        ListNode* prev = nullptr;

        while (first != nullptr && second != nullptr) {
            // Preserve the node after the current pair.
            ListNode* third = second->next;

            // Swap the two nodes.
            second->next = first;
            first->next = third;

            // Connect the previous part to the swapped pair.
            if (prev != nullptr) {
                prev->next = second;
            } else {
                head = second;
            }

            // Move to the next pair.
            prev = first;
            first = third;

            if (third != nullptr) {
                second = third->next;
            } else {
                second = nullptr;
            }
        }

        return head;
    }
};
```

## 9. Dry run: `1 -> 2 -> 3 -> 4 -> nullptr`

### Initial state

``` text
head -> 1 -> 2 -> 3 -> 4 -> nullptr

first = 1
second = 2
prev = nullptr
```

### First iteration

1.  Save node 3 in `third`.
2.  Set `2->next = 1`.
3.  Set `1->next = 3`.
4.  Since `prev` is null, set `head = 2`.
5.  Move `prev` to node 1, `first` to node 3, and `second` to node 4.

``` text
head -> 2 -> 1 -> 3 -> 4 -> nullptr
            ^    ^
           prev first
                 second = 4
```

### Second iteration

1.  Save `third = second->next`, which is null.
2.  Set `4->next = 3`.
3.  Set `3->next = nullptr`.
4.  Since `prev` is node 1, set `1->next = 4`.
5.  Advance the pointers; no further pair remains.

Final list:

``` text
2 -> 1 -> 4 -> 3 -> nullptr
```

Return `head`.

## 10. Key points to remember

1.  Save `second->next` before changing links. This prevents losing the
    remaining list.
2.  `second` becomes the new head of the current pair.
3.  The original `first` becomes the tail of the swapped pair.
4.  For the first pair, update `head`; for later pairs, update
    `prev->next`.
5.  After swapping, move `prev` to the original `first` node.
6.  Leave an unpaired final node unchanged.
7.  Return `head`, because the head may change during the first swap.

## 11. Test your understanding

Try answering these without looking at the implementation:

1.  Why must we save `third` before changing `second->next`?
2.  Why does `prev` move to the original `first` node after a swap?
3.  Why do we update `head` only when `prev == nullptr`?
4.  What is the output for `1 -> 2 -> 3 -> 4 -> 5`?
