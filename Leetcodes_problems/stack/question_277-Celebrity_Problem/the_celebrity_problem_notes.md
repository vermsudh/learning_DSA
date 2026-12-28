# The Celebrity Problem (C++)

## 1. Problem Definition
You are given an $n \times n$ binary matrix `M` representing $n$ people (`0` to `n - 1`):
- `M[i][j] == 1` means person `i` **knows** person `j`.
- `M[i][j] == 0` means person `i` **does NOT know** person `j`.

A **celebrity** is someone who:
1. **Knows nobody else:** `M[celeb][i] == 0` for all `i != celeb` (their **row** is all `0`s).
2. **Is known by everyone else:** `M[i][celeb] == 1` for all `i != celeb` (their **column** is all `1`s except the diagonal).

Return the index of the celebrity if one exists, or `-1` if there is no celebrity.

---

## 2. The One-Sentence Knockout Rule (Memory Hook)
> **"Compare two people `a` and `b`: if `a` knows `b` (`M[a][b] == 1`), throw `a` out and keep `b`. Otherwise (`M[a][b] == 0`), throw `b` out and keep `a`. Verify the last survivor."**

Every single comparison eliminates **exactly 1 non-celebrity**, guaranteeing at most **1 possible candidate** remains after $n - 1$ matches.

---

## 3. Sample Matrix Used in Dry Runs (`n = 4`)
```text
      0  1  2  3
  0 [ 0, 1, 1, 0 ]
  1 [ 0, 0, 0, 0 ]  <-- Row 1 is all 0s (knows nobody)
  2 [ 1, 1, 0, 0 ]
  3 [ 0, 1, 1, 0 ]
         ^
       Col 1 is all 1s (except M[1][1])
```
Expected Answer: **`1`**

---

## 4. Approach 1: Brute Force (Nested Loops)
Check every person `i` against every other person `j`. If `i` knows anyone (`M[i][j] == 1`) or someone does not know `i` (`M[j][i] == 0`), `i` cannot be the celebrity.

### C++ Implementation
```cpp
class Solution {
public:
    int celebrity(vector<vector<int>>& M) {
        int n = M.size();

        for (int i = 0; i < n; i++) {
            bool isCeleb = true;

            for (int j = 0; j < n; j++) {
                if (i == j) continue;

                if (M[i][j] == 1 || M[j][i] == 0) {
                    isCeleb = false;
                    break;
                }
            }

            if (isCeleb) {
                return i;
            }
        }

        return -1;
    }
};
```

---

## 5. Approach 2: Stack (Tournament Elimination)
Push all `0 .. n - 1` onto a stack. Repeatedly pop two people (`a` and `b`), eliminate the one who cannot be a celebrity, and push the survivor back. When 1 person remains, verify them.

### Dry Run (`n = 4`)
**Initial Stack (Bottom $\rightarrow$ Top):** `[0, 1, 2, 3]`

| Iteration | Popped `a` (1st) | Popped `b` (2nd) | `M[a][b]` | Eliminated | Pushed Back | Stack (Bottom $\rightarrow$ Top) |
| :---: | :---: | :---: | :---: | :--- | :---: | :--- |
| **1** | `3` | `2` | `M[3][2] = 1` | `3` knows `2` $\rightarrow$ **`3` out** | `2` | `[0, 1, 2]` |
| **2** | `2` | `1` | `M[2][1] = 1` | `2` knows `1` $\rightarrow$ **`2` out** | `1` | `[0, 1]` |
| **3** | `1` | `0` | `M[1][0] = 0` | `1` doesn't know `0` $\rightarrow$ **`0` out** | `1` | `[1]` |

Survivor: **`celeb = 1`**.

### Verification Loop (`celeb = 1`)
| `i` | `M[1][i]` (must be `0`) | `M[i][1]` (must be `1`) | Result |
| :---: | :---: | :---: | :--- |
| `0` | `0` | `1` | Pass |
| `1` | — | — | Skipped (`i == celeb`) |
| `2` | `0` | `1` | Pass |
| `3` | `0` | `1` | Pass |

Returns **`1`**.

### C++ Implementation
```cpp
class Solution {
public:
    int celebrity(vector<vector<int>>& M) {
        int n = M.size();
        stack<int> st;

        for (int i = 0; i < n; i++) {
            st.push(i);
        }

        while (st.size() > 1) {
            int a = st.top(); st.pop();
            int b = st.top(); st.pop();

            if (M[a][b] == 1) {
                st.push(b); // a knows b -> a cannot be celebrity
            } else {
                st.push(a); // a does not know b -> b cannot be celebrity
            }
        }

        int celeb = st.top();

        for (int i = 0; i < n; i++) {
            if (i != celeb && (M[celeb][i] == 1 || M[i][celeb] == 0)) {
                return -1;
            }
        }

        return celeb;
    }
};
```

---

## 6. Approach 3: Two Pointers (Optimal)
Same knockout rule as the Stack, without the extra stack memory. Start `i = 0` and `j = n - 1` and move the eliminated pointer inward until `i == j`.

```text
i = 0                     j = n - 1
  |                           |
 [0]   [1]   [2]   ...     [n-1]
```

### Dry Run (`n = 4`)
| Step | `i` | `j` | `M[i][j]` | Meaning | Eliminated | Pointer Move |
| :---: | :---: | :---: | :---: | :--- | :--- | :---: |
| **1** | `0` | `3` | `M[0][3] = 0` | `0` doesn't know `3` | `3` out | `j--` (`j = 2`) |
| **2** | `0` | `2` | `M[0][2] = 1` | `0` knows `2` | `0` out | `i++` (`i = 1`) |
| **3** | `1` | `2` | `M[1][2] = 0` | `1` doesn't know `2` | `2` out | `j--` (`j = 1`) |

Now `i == j == 1`. Verify **`cand = 1`** $\rightarrow$ returns **`1`**.

### C++ Implementation
```cpp
class Solution {
public:
    int celebrity(vector<vector<int>>& M) {
        int n = M.size();
        int i = 0, j = n - 1;

        while (i < j) {
            if (M[i][j] == 1) {
                i++; // i knows j -> i cannot be celebrity
            } else {
                j--; // i does not know j -> j cannot be celebrity
            }
        }

        int cand = i;
        for (int k = 0; k < n; k++) {
            if (k != cand && (M[cand][k] == 1 || M[k][cand] == 0)) {
                return -1;
            }
        }

        return cand;
    }
};
```

---

## 7. Common Mistakes & Edge Cases
- **Skipping the final verification loop:** The elimination loop *always* leaves 1 survivor, even when **no celebrity exists**. The final loop is mandatory to catch impostors and return `-1`.
- **Forgetting `i != celeb` in verification:** The diagonal `M[celeb][celeb]` can be `0` or `1` depending on the judge—always skip comparing a person with themselves.
- **No celebrity cases:** Everyone knows everyone, nobody knows anyone, or circular knowledge (`0 -> 1 -> 2 -> 0`). All caught by the final verification loop.

---

## 8. Complexity Summary
| Approach | Time Complexity | Auxiliary Space |
| :--- | :---: | :---: |
| **Brute Force (Nested Loops)** | $O(n^2)$ | $O(1)$ |
| **Stack (Tournament)** | $O(n)$ | $O(n)$ |
| **Two Pointers (Optimal)** | $O(n)$ | **$O(1)$** |

*(Total space is $O(n^2)$ for all three because of the input matrix `M`.)*

---

## 9. 3-Question Active Recall Checklist (Before Re-coding)
1. If `M[a][b] == 1`, who gets eliminated? (`a`, because a celebrity knows nobody.)
2. If `M[a][b] == 0`, who gets eliminated? (`b`, because everyone must know the celebrity.)
3. Why is the final `for` loop required? (Because elimination always leaves 1 survivor even when no celebrity exists.)