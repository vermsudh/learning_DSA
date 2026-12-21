# The Celebrity Problem

## 1. Problem Intuition (The Birthday Party Analogy)

Imagine `n` people at a party (labeled `0` to `n - 1`). A **Celebrity** is someone who satisfies **two rules**:
1. **Known by everyone:** Every other person knows the celebrity.
2. **Knows nobody:** The celebrity does not know anyone else.

> **Key Property:** There can be **at most ONE** celebrity at the party. (If A and B were both celebrities, A would have to know B, which breaks Rule 2.)

### Matrix Representation (`arr`)
You are given an $N \times N$ binary matrix `arr`:
* `arr[a][b] == 1` $\rightarrow$ Person `a` **knows** Person `b`.
* `arr[a][b] == 0` $\rightarrow$ Person `a` does **NOT** know Person `b`.

```text
          Knows 0?   Knows 1?   Knows 2?
Person 0 -> [  0   ,     1    ,     0   ]   <- Person 0 knows 1
Person 1 -> [  0   ,     0    ,     0   ]   <- Person 1 knows NOBODY (All 0s)
Person 2 -> [  0   ,     1    ,     0   ]   <- Person 2 knows 1
```
* Ignore the diagonal (`arr[i][i]`), since knowing yourself doesn't count.
* A valid celebrity `cand` has:
  * **Row `cand`:** All `0`s (for every `i != cand`).
  * **Col `cand`:** All `1`s (for every `i != cand`).

---

## 2. Approach 1: Stack Elimination ($O(N)$ Time, $O(N)$ Auxiliary Space)

### Core Pattern
1. **Push** every person (`0` to `n - 1`) onto a stack `st`.
2. **Knockout Loop (`while st.size() > 1`):** Pop the top two people (`a` and `b`) and ask: *"Does `a` know `b`?"*
   * If `arr[a][b] == 1`: `a` knows someone $\rightarrow$ `a` is disqualified; push `b` back.
   * If `arr[a][b] == 0`: `b` is not known by `a` $\rightarrow$ `b` is disqualified; push `a` back.
3. **Verify the Survivor (`cand = st.top()`):** Run one cross-check loop over the row and column of `cand` (skipping `i == cand`) to make sure they aren't an impostor.

---

### Visual Illustration (Stack Approach)

#### Step A: Push Everyone onto the Stack
```text
   TOP
    |
   [2]   <- Person 2
   [1]   <- Person 1
   [0]   <- Person 0
  -----
```

#### Step B: Round 1 — Pop Top Two (`2` and `1`)
```text
   Pop a = 2, b = 1
   Stack is now: [0]

   Ask: Does 2 know 1?  ->  arr[2][1] == 1  (YES!)
   Meaning: Person 2 knows someone -> DISQUALIFY 2!
   Action:  Push b (1) back onto the stack.
```
**Stack after Round 1:**
```text
   TOP
    |
   [1]   <- survivor
   [0]
  -----
```

#### Step C: Round 2 — Pop Top Two (`1` and `0`)
```text
   Pop a = 1, b = 0
   Stack is now: []  (empty temporarily)

   Ask: Does 1 know 0?  ->  arr[1][0] == 0  (NO!)
   Meaning: Person 1 does NOT know 0 -> 0 is NOT known by everyone -> DISQUALIFY 0!
   Action:  Push a (1) back onto the stack.
```
**Stack after Round 2:**
```text
   TOP
    |
   [1]   <- ONLY 1 survivor left! (st.size() == 1 -> STOP loop)
  -----
```

#### Step D: The Cross-Check Verification (`cand = 1`)
```text
                col 1 (Who knows 1?)
                      |
                      v
row 0:  [  0  ,      [1]     ,   0  ]   <- MUST be 1  (0 knows 1? YES)
row 1:  [ [0] ,      (0)     ,  [0] ]   <- MUST be 0  (1 knows 0/2? NO)
row 2:  [  0  ,      [1]     ,   0  ]   <- MUST be 1  (2 knows 1? YES)
```

---

### Dry Run Table (Stack Approach)

| Phase | Step | `st` (bottom → top) | Popped (`a`, `b`) | Check | Decision / Action | Result |
| :--- | :-: | :--- | :---: | :---: | :--- | :--- |
| **Push** | 1 | `[0, 1, 2]` | — | — | Push `0, 1, 2` | `st.size() == 3` |
| **Eliminate** | 2 | `[0]` | `a = 2, b = 1` | `arr[2][1] == 1` | `2` knows `1` → drop `2`, push `1` | `st = [0, 1]` |
| **Eliminate** | 3 | `[]` | `a = 1, b = 0` | `arr[1][0] == 0` | `1` doesn't know `0` → drop `0`, push `1` | `st = [1]` |
| **Verify** | 4 | `[1]` | `cand = 1` | `i = 0` | `arr[1][0] == 0` & `arr[0][1] == 1` | Pass |
| **Verify** | 5 | `[1]` | `cand = 1` | `i = 1` | `i == cand` → skip | Pass |
| **Verify** | 6 | `[1]` | `cand = 1` | `i = 2` | `arr[1][2] == 0` & `arr[2][1] == 1` | Pass → **return `1`** |

---

### C++ Implementation (Stack)

```cpp
#include <iostream>
#include <vector>
#include <stack>
using namespace std;

int findCelebrityStack(vector<vector<int>>& arr) {
    int n = arr.size();
    if (n == 0) return -1;

    stack<int> st;

    // Step 1: Push all candidates onto the stack
    for (int i = 0; i < n; i++) {
        st.push(i);
    }

    // Step 2: Knockout tournament until 1 candidate remains
    while (st.size() > 1) {
        int a = st.top(); st.pop();
        int b = st.top(); st.pop();

        if (arr[a][b] == 1) {
            // a knows b -> a is out, b stays in
            st.push(b);
        } else {
            // a does NOT know b -> b is out, a stays in
            st.push(a);
        }
    }

    // Step 3: Verify the last surviving candidate
    int cand = st.top();
    for (int i = 0; i < n; i++) {
        if (i == cand) continue;

        if (arr[cand][i] == 1 || arr[i][cand] == 0) {
            return -1;
        }
    }

    return cand;
}

int main() {
    vector<vector<int>> arr = {
        {0, 1, 0},
        {0, 0, 0},
        {0, 1, 0}
    };

    cout << findCelebrityStack(arr) << endl;  // Output: 1
    return 0;
}
```

---

## 3. Approach 2: Two Pointers ($O(N)$ Time, $O(1)$ Auxiliary Space)

### Core Optimization
Instead of storing all `n` candidates in a stack, place two pointers at opposite ends (`i = 0` and `j = n - 1`). Move whichever pointer gets disqualified inward until `i == j`.

```text
i = 0                     j = n - 1
  |                           |
 [0]   [1]   [2]   ...     [n-1]
```

* If `arr[i][j] == 1` $\rightarrow$ `i` knows `j` $\rightarrow$ `i` is disqualified $\rightarrow$ `i++`.
* If `arr[i][j] == 0` $\rightarrow$ `i` does **not** know `j` $\rightarrow$ `j` is disqualified $\rightarrow$ `j--`.

---

### Dry Run Table (Two Pointers)

#### Case A: Celebrity Exists (`n = 3`)
| Step | `i` | `j` | `arr[i][j]` | Meaning | Action |
| :-: | :-: | :-: | :-: | :--- | :--- |
| 1 | 0 | 2 | `0` | Person 0 does **not** know Person 2 → `2` is out | `j--` (`j = 1`) |
| 2 | 0 | 1 | `1` | Person 0 **knows** Person 1 → `0` is out | `i++` (`i = 1`) |
| End | 1 | 1 | — | `i < j` is false, loop stops | `cand = 1` |

* **Cross-Check (`cand = 1`):**
  * `k = 0`: `arr[1][0] == 0` and `arr[0][1] == 1` $\rightarrow$ Pass.
  * `k = 1`: Skipped (`k == cand`).
  * `k = 2`: `arr[1][2] == 0` and `arr[2][1] == 1` $\rightarrow$ Pass.
  * **Returns `1`.**

#### Case B: No Celebrity Exists (Edge Case)
```text
      0  1  2
  0 [ 0, 1, 0 ]
  1 [ 0, 0, 1 ]   <- Person 1 knows Person 2!
  2 [ 0, 1, 0 ]
```
* **Elimination:** Leaves `cand = 1` as the last survivor.
* **Cross-Check:** At `k = 2`, `arr[1][2] == 1` fails immediately $\rightarrow$ **Returns `-1`.**

---

### C++ Implementation (Two Pointers)

```cpp
#include <iostream>
#include <vector>
using namespace std;

int findCelebrityTwoPointers(vector<vector<int>>& arr) {
    int n = arr.size();
    if (n == 0) return -1;

    // Step 1: Two-pointer elimination
    int i = 0;
    int j = n - 1;

    while (i < j) {
        if (arr[i][j] == 1) {
            // i knows j -> i cannot be a celebrity
            i++;
        } else {
            // i does NOT know j -> j cannot be a celebrity
            j--;
        }
    }

    // Step 2: Verify the single surviving candidate
    int cand = i;
    for (int k = 0; k < n; k++) {
        if (k == cand) continue;

        if (arr[cand][k] == 1 || arr[k][cand] == 0) {
            return -1;
        }
    }

    return cand;
}

int main() {
    vector<vector<int>> arr = {
        {0, 1, 0},
        {0, 0, 0},
        {0, 1, 0}
    };

    cout << findCelebrityTwoPointers(arr) << endl;  // Output: 1
    return 0;
}
```

---

## 4. Complexity Summary

| Approach | Time Complexity | Auxiliary Space | Total Space (incl. input matrix) |
| :--- | :---: | :---: | :---: |
| **Stack Elimination** | $O(N)$ | $O(N)$ | $O(N^2)$ |
| **Two Pointers** | $O(N)$ | $O(1)$ | $O(N^2)$ |

*Notice: Both approaches avoid scanning the full $N \times N$ matrix by eliminating one candidate per comparison.*

---

## 5. Edge Cases & Common Mistakes

* **Empty matrix (`n == 0`):** Guard with `if (n == 0) return -1;` to avoid out-of-bounds access.
* **Single person (`n == 1`):** Both loops skip elimination and verification cleanly and return `0`.
* **No celebrity exists:** The elimination loop *always* leaves 1 survivor, so **never skip the final cross-check loop**.
* **Stack loop condition bug:** Use `while (st.size() > 1)` (NOT `> 0`), because each iteration pops two elements (`a` and `b`).
* **Self-comparison bug:** Always skip `i == cand` (`k == cand`) during verification, otherwise `arr[cand][cand] == 0` will falsely return `-1`.