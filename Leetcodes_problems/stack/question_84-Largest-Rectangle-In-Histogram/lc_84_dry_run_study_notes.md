# LC 84: Largest Rectangle in Histogram — Dry Run & Study Notes

## 1. Visual Intuition ("Stretching Bar" Model)

For every bar $i$ with height `heights[i]`, imagine standing on top of bar $i$ and stretching your arms left and right at that exact height:

* Your arms can pass freely over any bar **taller than or equal to** `heights[i]`.
* Your arms get **blocked** the moment they hit a bar **strictly shorter** than `heights[i]`.

```text
Index:    0   1   2   3   4   5
Heights: [2,  1,  5,  6,  2,  3]

              6
          5  [ ]
          [ ][ ]
          [ ][ ]      3
      2   [ ][ ]  2  [ ]
     [ ]  [ ][ ] [ ] [ ]
     [ ]1 [ ][ ] [ ] [ ]
     [ ][ ][ ][ ][ ] [ ]
     ---------------------
idx:  0  1  2  3  4   5
```

* **`left[i]` (Previous Smaller Index):** The index of the first bar to the **left** of $i$ that is strictly shorter than `heights[i]` (or `-1` if no such bar exists).
* **`right[i]` (Next Smaller Index):** The index of the first bar to the **right** of $i$ that is strictly shorter than `heights[i]` (or $n$ if no such bar exists).
* **Width Formula:** Since the bars at `left[i]` and `right[i]` are the **walls** that block expansion, the valid bars lie strictly *between* them:
  $$
  \text{width} = \text{right}[i] - \text{left}[i] - 1
  $$

---

## 2. Pass 1: Finding `right` (Next Smaller Element Index)

* **Direction:** Right to Left ($i = n - 1$ down to $0$, where $n = 6$).
* **Stack Invariant:** Strictly increasing heights from bottom to top (storing **indices**).
* **Pop Condition:** `while (!st.empty() && heights[i] <= heights[st.top()]) st.pop();`
* **Empty Stack Default:** `right[i] = n` ($6$).

| Step (`i`) | `heights[i]` | `while` Loop Action (`heights[i] <= heights[st.top()]`)                                                | `st.empty()`?  | `right[i]`  | Stack `st` After Push (Bottom $\rightarrow$ Top) |
| :----------- | :------------- | :--------------------------------------------------------------------------------------------------------- | :--------------- | :------------ | :--------------------------------------------------- |
| **5**  | `3`          | Stack empty $\rightarrow$ skip                                                                           | Yes              | `6` ($n$) | `[5]` *(val: 3)*                                 |
| **4**  | `2`          | `2 <= heights[5]` (`3`) $\rightarrow$ pop `5`                                                      | Yes              | `6` ($n$) | `[4]` *(val: 2)*                                 |
| **3**  | `6`          | `6 <= heights[4]` (`2`) is False $\rightarrow$ stop                                                  | No (`top = 4`) | `4`         | `[4, 3]` *(vals: 2, 6)*                          |
| **2**  | `5`          | `5 <= heights[3]` (`6`) $\rightarrow$ pop `35 <= heights[4]` (`2`) is False $\rightarrow$ stop | No (`top = 4`) | `4`         | `[4, 2]` *(vals: 2, 5)*                          |
| **1**  | `1`          | `1 <= heights[2]` (`5`) $\rightarrow$ pop `21 <= heights[4]` (`2`) $\rightarrow$ pop `4`     | Yes              | `6` ($n$) | `[1]` *(val: 1)*                                 |
| **0**  | `2`          | `2 <= heights[1]` (`1`) is False $\rightarrow$ stop                                                  | No (`top = 1`) | `1`         | `[1, 0]` *(vals: 1, 2)*                          |

**Resulting `right` array:**

```text
Index:  0   1   2   3   4   5
right: [1,  6,  4,  4,  6,  6]
```

---

## 3. Pass 2: Finding `left` (Previous Smaller Element Index)

* **First:** Clear the stack (`while (!st.empty()) st.pop();`).
* **Direction:** Left to Right ($i = 0$ up to $n - 1$).
* **Stack Invariant:** Strictly increasing heights from bottom to top (storing **indices**).
* **Pop Condition:** `while (!st.empty() && heights[i] <= heights[st.top()]) st.pop();`
* **Empty Stack Default:** `left[i] = -1`.

| Step (`i`) | `heights[i]` | `while` Loop Action (`heights[i] <= heights[st.top()]`)                                                                                                 | `st.empty()`?  | `left[i]` | Stack `st` After Push (Bottom $\rightarrow$ Top) |
| :----------- | :------------- | :---------------------------------------------------------------------------------------------------------------------------------------------------------- | :--------------- | :---------- | :--------------------------------------------------- |
| **0**  | `2`          | Stack empty $\rightarrow$ skip                                                                                                                            | Yes              | `-1`      | `[0]` *(val: 2)*                                 |
| **1**  | `1`          | `1 <= heights[0]` (`2`) $\rightarrow$ pop `0`                                                                                                       | Yes              | `-1`      | `[1]` *(val: 1)*                                 |
| **2**  | `5`          | `5 <= heights[1]` (`1`) is False $\rightarrow$ stop                                                                                                   | No (`top = 1`) | `1`       | `[1, 2]` *(vals: 1, 5)*                          |
| **3**  | `6`          | `6 <= heights[2]` (`5`) is False $\rightarrow$ stop                                                                                                   | No (`top = 2`) | `2`       | `[1, 2, 3]` *(vals: 1, 5, 6)*                    |
| **4**  | `2`          | `2 <= heights[3]` (`6`) $\rightarrow$ pop `32 <= heights[2]` (`5`) $\rightarrow$ pop `22 <= heights[1]` (`1`) is False $\rightarrow$ stop | No (`top = 1`) | `1`       | `[1, 4]` *(vals: 1, 2)*                          |
| **5**  | `3`          | `3 <= heights[4]` (`2`) is False $\rightarrow$ stop                                                                                                   | No (`top = 4`) | `4`       | `[1, 4, 5]` *(vals: 1, 2, 3)*                    |

**Resulting `left` array:**

```text
Index:  0   1   2   3   4   5
left:  [-1, -1, 1,  2,  1,  4]
```

---

## 4. Pass 3: Calculating Width & Maximum Area

Now combine `heights[i]`, `left[i]`, and `right[i]` for every bar $i$:

| Index (`i`) | `heights[i]` | `left[i]` | `right[i]` | `width = right[i] - left[i] - 1` | `area = heights[i] * width` | `maxArea`      |
| :------------ | :------------- | :---------- | :----------- | :--------------------------------- | :---------------------------- | :--------------- |
| **0**   | `2`          | `-1`      | `1`        | $1 - (-1) - 1 = 1$               | $2 \times 1 = 2$            | `2`            |
| **1**   | `1`          | `-1`      | `6`        | $6 - (-1) - 1 = 6$               | $1 \times 6 = 6$            | `6`            |
| **2**   | `5`          | `1`       | `4`        | $4 - 1 - 1 = 2$                  | $5 \times 2 = 10$           | **`10`** |
| **3**   | `6`          | `2`       | `4`        | $4 - 2 - 1 = 1$                  | $6 \times 1 = 6$            | `10`           |
| **4**   | `2`          | `1`       | `6`        | $6 - 1 - 1 = 4$                  | $2 \times 4 = 8$            | `10`           |
| **5**   | `3`          | `4`       | `6`        | $6 - 4 - 1 = 1$                  | $3 \times 1 = 3$            | `10`           |

* **Final Answer:** **`10`** (formed by bars at indices `2` and `3`, with height `5` and width `2`).

---

## 5. Why `right[i] = n` (and `left[i] = -1`) When `st.empty()`?

When `st.empty()` is true while scanning to the right, it means **no bar to the right of index $i$ is shorter than `heights[i]`**—so the rectangle can stretch all the way to the very end of the histogram (index $n - 1$).

1. **Symmetry of Virtual Boundary Walls:**
   * Imagine two imaginary walls of height `0` just outside the array: one at index **`-1`** on the left, and one at index **`n`** on the right.
   * Because both walls have height `0`, they block every positive-height bar from expanding past the array's edges.
2. **Keeping One Universal Width Formula:**
   * Because `right[i]` represents the **first index that blocks expansion** (not the last valid index), the last valid index is `n - 1`, making the blocking boundary `n`.
   * Plugging `right[i] = n` into `right[i] - left[i] - 1` works seamlessly without needing any `if/else` special cases:
     * **Example (`i = 1`, `heights[1] = 1`):** No shorter bar exists on either side (`left[1] = -1`, `right[1] = 6`).
       $$
       \text{width} = 6 - (-1) - 1 = 6 \text{ (covers the entire array!)}
       $$
     * **Example (`i = 4`, `heights[4] = 2`):** Blocked at index `1` on the left (`left[4] = 1`), and unblocked all the way to the end on the right (`right[4] = 6`).
       $$
       \text{width} = 6 - 1 - 1 = 4 \text{ (covers indices 2, 3, 4, 5)}
       $$
   * If we had used `-1` for `right[i]` instead of `n`, `right[i] - left[i] - 1` would produce negative widths!

---

## 6. Reference C++ Implementation & Complexity

```cpp
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();
        vector<int> right(n, 0);
        vector<int> left(n, 0);
        stack<int> st;

        // 1. Next Smaller Element index (Right boundary)
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && heights[i] <= heights[st.top()]) {
                st.pop();
            }
            right[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        // Clear stack before reusing
        while (!st.empty()) {
            st.pop();
        }

        // 2. Previous Smaller Element index (Left boundary)
        for (int i = 0; i < n; i++) {
            while (!st.empty() && heights[i] <= heights[st.top()]) {
                st.pop();
            }
            left[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        // 3. Compute max area across all bars
        int maxArea = 0;
        for (int i = 0; i < n; i++) {
            int width = right[i] - left[i] - 1;
            maxArea = max(maxArea, heights[i] * width);
        }

        return maxArea;
    }
};
```

* **Time Complexity:** $O(N)$ — Each of the $N$ indices is pushed once and popped at most once in the `right` pass, pushed/popped at most once in the `left` pass, and visited once in the area pass ($O(N) + O(N) + O(N) = O(N)$).
* **Auxiliary Space Complexity:** $O(N)$ — Two boundary vectors (`left` and `right` of size $N$) plus the stack `st` (up to size $N$ in the worst case).
