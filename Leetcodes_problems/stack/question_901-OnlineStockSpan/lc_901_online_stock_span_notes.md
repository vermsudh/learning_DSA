# LeetCode 901: Online Stock Span

* **Difficulty:** Medium
* **Pattern:** Monotonic Decreasing Stack (Previous Greater Element)
* **Language:** C++

---

## 1. Problem Statement & Intuition

Design an algorithm that collects daily price quotes for a stock and returns the **span** of that stock's price for the current day.

* **What is Stock Span?** The maximum number of **consecutive days** (starting from today and going backward) for which the stock price was **less than or equal to (`<=`)** today's price.
* **Key Rule:** Today always counts as part of its own span, so the minimum possible span for any day is `1`.

### Real-World Analogy
Imagine standing in a line of people of different heights looking backward toward the front of the line:
* Anyone shorter than or equal to your height gets blocked behind you—you "absorb" them into your count, and they never need to be checked again by taller people behind you.
* The first person strictly taller than you (`prevHigh`) stops your line of sight.

---

## 2. Converting a Loop Solution into a LeetCode Class (OOPs Mental Model)

When solving "online" stream problems (like `StockSpanner`), you don't receive a `vector<int> prices` upfront. Instead, LeetCode's backend acts as the `for` loop and calls `next(price)` once per day:

1. **Class Member Variables = Variables *above* your `for` loop:**
   * Anything declared inside `next()` gets destroyed as soon as `next()` returns.
   * Declaring `stack<pair<int, int>> st;` inside `class StockSpanner` keeps the stack alive in memory across every `next(price)` call.
2. **`StockSpanner()` Constructor = Setup *before* the `for` loop:**
   * Runs **once** when `new StockSpanner()` is created. Since `std::stack` is empty by default in C++, the constructor body can remain empty.
3. **`int next(int price)` = The body of *one single iteration*:**
   * Executes the logic for today's `price` and returns today's `span`.

---

## 3. Two Optimal Ways to Represent the Stack

| Approach | Stack Type | Formula | Pros |
| :--- | :--- | :--- | :--- |
| **Index-based** (Lecture style) | `stack<pair<int, int>>` storing `{price, index}` + `int idx = 0` | `span = idx - prevHighIdx` (or `idx + 1` if empty) | Matches `i - prevHigh` directly |
| **Span-aggregation** (Cleanest) | `stack<pair<int, int>>` storing `{price, span}` | `span += st.top().second` while popping | No `idx` counter or empty-stack `if/else` needed |

---

## 4. Step-by-Step Dry Run & Stack Visualization

**Input Sequence:** `prices = [100, 80, 60, 70, 60, 75, 85]`

| Call | `price` | Stack Before (`Top -> Bottom`) | Action (`while !st.empty() && price >= st.top().first`) | Returned `span` | Stack After (`Top -> Bottom`) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **1** | `100` | `Empty` | Stack is empty $\rightarrow$ skip loop | **`1`** | `{100, 1}` |
| **2** | `80` | `{100, 1}` | `80 >= 100` is False $\rightarrow$ stop | **`1`** | `{80, 1}, {100, 1}` |
| **3** | `60` | `{80, 1}, {100, 1}` | `60 >= 80` is False $\rightarrow$ stop | **`1`** | `{60, 1}, {80, 1}, {100, 1}` |
| **4** | `70` | `{60, 1}, {80, 1}, {100, 1}` | Pop `{60, 1}` (`span = 1 + 1 = 2`); `70 >= 80` False $\rightarrow$ stop | **`2`** | `{70, 2}, {80, 1}, {100, 1}` |
| **5** | `60` | `{70, 2}, {80, 1}, {100, 1}` | `60 >= 70` is False $\rightarrow$ stop | **`1`** | `{60, 1}, {70, 2}, {80, 1}, {100, 1}` |
| **6** | `75` | `{60, 1}, {70, 2}, {80, 1}, {100, 1}` | Pop `{60, 1}` (`span = 2`), Pop `{70, 2}` (`span = 4`); `75 >= 80` False $\rightarrow$ stop | **`4`** | `{75, 4}, {80, 1}, {100, 1}` |
| **7** | `85` | `{75, 4}, {80, 1}, {100, 1}` | Pop `{75, 4}` (`span = 5`), Pop `{80, 1}` (`span = 6`); `85 >= 100` False $\rightarrow$ stop | **`6`** | `{85, 6}, {100, 1}` |

### Visual Snapshot at Call 6 (`price = 75`)
```text
Before next(75):          Pop {60,1} & {70,2}:       After pushing {75,4}:
      TOP                         TOP                         TOP
       |                           |                           |
   [{60, 1}]  (popped)             |                       [{75, 4}]
   [{70, 2}]  (popped)             |                           |
   [{80, 1}]  ---------->      [{80, 1}]  ------------>    [{80, 1}]
   [{100, 1}]                  [{100, 1}]                  [{100, 1}]
```

---

## 5. C++ Implementation

```cpp
#include <stack>
#include <utility>
using namespace std;

class StockSpanner {
public:
    // Stores {price, span} in strictly decreasing order of price from bottom to top
    stack<pair<int, int>> st;

    StockSpanner() {
        // Called once when the StockSpanner object is created
    }
    
    int next(int price) {
        // Every day counts at least as 1 (itself)
        int span = 1;

        // Absorb consecutive previous days whose price was <= today's price
        while (!st.empty() && price >= st.top().first) {
            span += st.top().second;
            st.pop();
        }

        // Push today's price along with its total accumulated span
        st.push({price, span});

        return span;
    }
};
```

---

## 6. Edge Cases & Common Mistakes

### Edge Cases Covered
1. **First Day / Empty Stack:** `!st.empty()` prevents calling `st.top()` on an empty stack; `span` stays `1` and `{price, 1}` is pushed.
2. **Duplicate Consecutive Prices (e.g., `[100, 80, 80]`):** Using `>=` (instead of strict `>`) ensures equal prices are popped and combined into today's span (`1, 1, 2`).
3. **Strictly Increasing Prices (e.g., `[10, 20, 30, 40]`):** Every day pops the previous entry, returning `1, 2, 3, 4` while keeping stack size at `1`.
4. **Strictly Decreasing Prices (e.g., `[100, 90, 80, 70]`):** Nothing is ever popped, returning `1, 1, 1, 1` while stack grows to size $N$.

### Common Mistakes to Avoid
* **Pushing before the `while` loop:** If you push `{price, span}` before running the `while` loop, `price >= st.top().first` will immediately match and pop itself! Always pop first, push last.
* **Using `span++` instead of `span += st.top().second`:** Once `{60, 1}` has already been popped and merged into `{70, 2}`, `{60, 1}` is gone from the stack. When `75` later pops `{70, 2}`, adding `st.top().second` (`+2`) ensures `60` is still counted!
* **Forgetting `!st.empty()`:** Calling `st.top()` or `st.pop()` on an empty `std::stack` in C++ causes undefined behavior / segmentation fault.

---

## 7. Complexity Analysis

Let $N$ be the total number of calls to `next(price)`:

* **Time Complexity:** **$O(1)$ Amortized per call** ($O(N)$ total across $N$ calls).
  * *Why?* Even though there is a `while` loop inside `next()`, every `{price, span}` pair is **pushed once** and can be **popped at most once** across the entire lifetime of the object. Thus, across $N$ calls, there are at most $N$ pushes and $N$ pops ($2N$ stack operations total).
* **Auxiliary Space Complexity:** **$O(N)$** in the worst case.
  * *Why?* If the stock prices arrive in strictly decreasing order (e.g., `[100, 90, 80, ...]`), no elements are ever popped, so the stack stores all $N$ pairs.