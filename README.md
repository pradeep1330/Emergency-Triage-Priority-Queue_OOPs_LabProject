# Emergency Triage Priority Queue (Project P04)

A console-based **Hospital Management** application written in C++ that simulates an emergency ward triage system. Instead of relying on C++ STL containers, this project implements a custom generic `PriorityQueue<T>` class template backed by a dynamically allocated circular array to ensure critical patients are always treated first.

---

## Student & Academic Details

| Field | Details |
| :--- | :--- |
| **Student Name** | Pradeep Pankaj |
| **Roll Number** | 25EACCS226 |
| **Course & Branch** | B.Tech in Computer Science and Engineering (CSE) |
| **Year & Semester** | 2nd Year — 3rd Semester |
| **Section & Batch** | Section D (Beta 3) |
| **Subject** | Object Oriented Programming Lab (`3CS4-06`) |
| **Assigned Project** | P04 — Emergency Triage Priority Queue (Hospital Management) |
| **Email** | `Pradeeppankaj601@gmail.com` |
| **GitHub Profile** | [github.com/pradeep1330](https://github.com/pradeep1330) |
| **Institution** | Arya College of Engineering, Kukas, Jaipur (Affiliated to RTU, Kota) |

---

## Problem Statement & Triage Rules

In a hospital emergency room, patients must be attended based on medical urgency rather than simple arrival order. This system enforces the following rules:
1. **Severity-Based Priority:** Every patient is assigned a severity score from `1` to `4` (`1 = Critical`, `2 = Urgent`, `3 = Moderate`, `4 = Normal`). Lower numbers represent higher priority.
2. **FIFO Tie-Breaking:** If two or more patients have the exact same severity score, the patient who arrived earlier (`arrival` order) is served first.
3. **No STL Containers:** Built completely from scratch using raw pointers, dynamic arrays, and templates without `std::vector`, `std::queue`, or `std::priority_queue`.

---

## Key Features

- **Generic `PriorityQueue<T>` Template:** Designed to store any object type that supports `<` comparison.
- **Circular Array Implementation:** Uses modulo indexing `(front + i) % cap` to efficiently manage front wrapping and element shifting.
- **Automatic Dynamic Resizing:** Starts with an initial capacity of `4`. Whenever the queue reaches full capacity, it doubles its size (`4 -> 8 -> 16`), copies elements in logical priority order, frees the old block, and logs a live growth trace on the console.
- **Safe Memory Cleanup:** Releases all dynamically allocated heap memory inside the class destructor (`~PriorityQueue()`).
- **Custom Exception Handling:** Throws and catches `EmptyQueueException` if `dequeue()` is called when no patients are waiting.
- **10-Patient Console Simulation:** Includes a built-in demo with 10 patients demonstrating priority sorting, tie-breaking, array resizing, and exception handling.

---

## Memory Management Explanation

1. **Initial Allocation:** The constructor `PriorityQueue(int initialCap = 4)` allocates an array of type `T` on the heap using `arr = new T[cap]`.
2. **Dynamic Expansion (`resize()`):** When `count == cap`:
   - A new array of double capacity (`newCap = cap * 2`) is allocated via `T* temp = new T[newCap]`.
   - Existing elements are copied in logical priority order from `(front + i) % cap` into `temp[i]`, resetting `front` to `0`.
   - The previous array is immediately deallocated using `delete[] arr` before reassigning `arr = temp`, preventing memory leaks during growth.
3. **Destructor Deallocation (`~PriorityQueue()`):** When a `PriorityQueue` object goes out of scope (at the end of `demoTenPatients()` or `main()`), the destructor executes `delete[] arr` and prints a confirmation trace showing the freed capacity.

---

## OOP Concepts Implemented

| OOP Concept | Implementation in Project |
| :--- | :--- |
| **Class Templates** | `template <typename T> class PriorityQueue` makes the data structure reusable for any type. |
| **Constructors & Destructors** | Parameterized/default constructors initialize queue state and `Patient` attributes; `~PriorityQueue()` frees dynamic memory. |
| **Dynamic Memory Allocation** | Heap allocation (`new T[...]`) and deallocation (`delete[]`) managed manually inside `PriorityQueue`. |
| **Operator Overloading** | `Patient::operator<` defines priority rules (severity first, arrival order second). |
| **Exception Handling** | `EmptyQueueException` inherits from `std::exception` and overrides `what()` to handle underflow cleanly. |
| **Encapsulation** | Queue internals (`arr`, `cap`, `front`, `count`) and `resize()` are kept `private`, exposing only clean public methods (`enqueue`, `dequeue`, `isEmpty`, `size`). |

---

## Project Structure

```text
Emergency-Triage-Priority-Queue/
├── main.cpp      # Source code (EmptyQueueException, Patient, PriorityQueue<T>, 10-patient demo & menu)
└── README.md     # Project documentation, memory design, and execution instructions
```

---

## How to Compile and Run

### 1. Clone the Repository
```bash
git clone https://github.com/pradeep1330/Emergency-Triage-Priority-Queue.git
cd Emergency-Triage-Priority-Queue
```

### 2. Compile the Program
```bash
g++ main.cpp -o triage
```

### 3. Run the Executable
- **Windows (CMD / PowerShell):**
  ```powershell
  triage.exe
  ```
- **Linux / macOS / Git Bash:**
  ```bash
  ./triage
  ```

---
