# LC 622: Design Circular Queue (C++)

## 1. Core Intuition
A **Circular Queue** is a fixed-size FIFO (First-In, First-Out) data structure where the back of the array wraps around to the front using the modulo operator (`% capacity`). Instead of shifting elements or wasting freed slots at the front after `deQueue()`, we reuse those slots seamlessly.

---

## 2. Deep Dive: What Does `arr = new int[capacity];` Actually Do?

This is a **two-step handshake** in C++:
1. **`int* arr;` (at the top of the class):** Declares a **pointer variable** that can store a memory address. No array exists yet—it's just a blank keychain tag.
2. **`arr = new int[capacity];` (inside the constructor):** Asks the **heap** at runtime for `capacity` contiguous integer slots and stores the **memory address of the first slot (`index 0`)** inside `arr`.

### Real-World Analogy: The Locker Key
- **`int* arr;`** = Buying a blank keychain tag (holds an address, not the lockers themselves).
- **`arr = new int[capacity];`** = Renting `capacity` lockers side-by-side from the manager (`new`) and writing locker `#0`'s number on your tag (`arr`).

### Visual Diagram (`capacity = 3`)

**Before `arr = new int[capacity];`:**
```text
arr  --->  [ ??? ]   (Empty pointer — no storage reserved yet)
```

**After `arr = new int[capacity];`:**
```text
                  Heap Memory (3 contiguous int slots)
                +-------+-------+-------+
arr  -------->  |  [0]  |  [1]  |  [2]  |
 (0x100)        +-------+-------+-------+
                 0x100   0x104   0x108
```
When you write `arr[rear] = value;`, C++ starts at `0x100`, jumps forward `rear` integer slots, and writes `value` there.

### Why Heap Memory Instead of Stack Memory?
| Feature | Stack Memory (`int arr[k]`) | Heap Memory (`new int[capacity]`) |
| :--- | :--- | :--- |
| **Size** | Must be known at compile time | Can be decided at runtime (`size` parameter) |
| **Lifetime** | Destroyed when the constructor ends | Stays alive until explicitly freed with `delete[]` |
| **Capacity** | Small (risk of stack overflow) | Large (built for dynamic data structures) |

### Memory Cleanup (Destructor)
Because `new int[capacity]` allocates memory on the heap, C++ does **not** free it automatically when the object is destroyed. Always pair it with a destructor to avoid memory leaks:
```cpp
~MyCircularQueue() {
    delete[] arr; // Match [] with new int[...]
}
```

> **One-Line Memory Hook:** *"`arr = new int[capacity];` creates `capacity` integer boxes on the heap and saves the address of the very first box in the pointer `arr`."*

---

## 3. Why Use a Constructor?
- **Top of the class:** *Declares* the properties (`front`, `rear`, `arr`, `capacity`, `currentSize`).
- **Constructor (`MyCircularQueue(int size)`):** Runs **once** when the object is created to *initialize* those properties (otherwise primitive `int` and `int*` members start with garbage values and accessing `arr` crashes).
- **Methods (`enQueue`, `deQueue`, etc.):** Run **many times** to read and update that already-initialized state.

---

## 4. Circular Wrap-Around & Dry Run (`capacity = 3`)

The modulo operator (`% capacity`) keeps both `front` and `rear` strictly inside `[0, capacity - 1]`.

| Operation | `front` | `rear` | `currentSize` | Array State `[0, 1, 2]` | Notes |
| :--- | :---: | :---: | :---: | :--- | :--- |
| Init (`size = 3`) | `0` | `-1` | `0` | `[ _, _, _ ]` | Empty |
| `enQueue(10)` | `0` | `0` | `1` | `[ 10, _, _ ]` | `rear = (-1 + 1) % 3 = 0` |
| `enQueue(20)` | `0` | `1` | `2` | `[ 10, 20, _ ]` | `rear = (0 + 1) % 3 = 1` |
| `enQueue(30)` | `0` | `2` | `3` | `[ 10, 20, 30 ]` | Full (`currentSize == 3`) |
| `deQueue()` | `1` | `2` | `2` | `[ 10, 20, 30 ]` | `front = (0 + 1) % 3 = 1` (slot `0` reusable) |
| `enQueue(40)` | `1` | `0` | `3` | `[ 40, 20, 30 ]` | `rear = (2 + 1) % 3 = 0` (wraps around!) |

---

## 5. Complete C++ Implementation

```cpp
class MyCircularQueue {
    int front, rear;
    int* arr;
    int capacity, currentSize;

public:
    MyCircularQueue(int size) {
        capacity = size;
        currentSize = 0;
        front = 0;
        rear = -1;
        arr = new int[capacity];
    }

    ~MyCircularQueue() {
        delete[] arr;
    }

    bool enQueue(int value) {
        if (isFull()) return false;
        rear = (rear + 1) % capacity;
        arr[rear] = value;
        currentSize++;
        return true;
    }

    bool deQueue() {
        if (isEmpty()) return false;
        front = (front + 1) % capacity;
        currentSize--;
        return true;
    }

    int Front() {
        if (isEmpty()) return -1;
        return arr[front];
    }

    int Rear() {
        if (isEmpty()) return -1;
        return arr[rear];
    }

    bool isEmpty() {
        return currentSize == 0;
    }

    bool isFull() {
        return currentSize == capacity;
    }
};
```

---

## 6. Common Mistakes & Edge Cases
- **Thinking `arr` itself connects front to back:** `arr` only points to a normal flat row of memory slots; `(front + 1) % capacity` and `(rear + 1) % capacity` create the circular behavior.
- **Forgetting `delete[] arr;`:** Leaks heap memory when the queue object is destroyed.
- **Using `delete arr;` instead of `delete[] arr;`:** Undefined behavior when freeing an array allocated with `new[]`.
- **Empty queue calls:** Always guard `deQueue()`, `Front()`, and `Rear()` with `isEmpty()`.
- **Full queue calls:** Always guard `enQueue()` with `isFull()`.

---

## 7. Complexity Summary
- **Time Complexity:** $O(1)$ for every operation (`enQueue`, `deQueue`, `Front`, `Rear`, `isEmpty`, `isFull`).
- **Space Complexity:** $O(k)$ where $k$ is `capacity` (the fixed-size array allocated on the heap).