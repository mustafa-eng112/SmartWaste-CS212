# Smart Waste Management System

CS212 - Data Structures project.

A console program in C++ that manages smart garbage bins in a city. Each bin has an ID, a zone and a fill level (%). Bins that reach 80% or more are marked **Urgent** and wait in a queue so a truck can be sent to them in order.

## Data Structures Used

| Structure | Used for |
|---|---|
| Linked List | Stores all the bins (add, update, delete, search, display) |
| Queue | Urgent bins (80% or more) waiting for a truck, first come first served |
| Stack | Saves every dispatch so the last one can be undone |
| BST | Bins ordered by fill level, used for alerts, traversals and search |

Algorithms: **Bubble Sort** (sort bins by fill level), then a fill level is searched in the **Linked List** (node by node) and in the **BST**.

All data structures are written by hand, no STL containers are used.

## Project Files

```
SmartWaste/
├── src/
│   └── SmartWaste.cpp      // full source code
├── docs/
│   └── Documentation.pdf   // project documentation
├── screenshots/            // screenshots of the program running
├── tests/
│   └── TestCases.md        // test cases and results
└── README.md
```

## Setup

You need one of these:
- **Visual Studio 2022** with "Desktop development with C++" installed, or
- Any C++ compiler like **g++** (MinGW on Windows)

## How to Compile and Run

### Visual Studio
1. Create a new project: **Console App (C++)**
2. Replace the code in the main `.cpp` file with the code from `src/SmartWaste.cpp`
3. Press **Ctrl + F5** to build and run

### g++ (Command Line)
```
g++ src/SmartWaste.cpp -o SmartWaste
./SmartWaste
```
On Windows run `SmartWaste.exe` instead of `./SmartWaste`.

## How to Use

When the program starts, the menu shows up:

```
----- Smart Bins Menu -----
1) Add bin
2) Update bin
3) Delete bin
4) Search bin by ID
5) Display all bins
6) Dispatch urgent bin
7) Undo last dispatch
8) BST alert + traversals + sort & search
9) Show queue and stack
0) Exit
```

| Option | What it does |
|---|---|
| 1 | Add a new bin (ID, zone, fill %). If fill is 80% or more it goes to the urgent queue |
| 2 | Change the zone and fill of a bin |
| 3 | Delete a bin (also removed from the queue) |
| 4 | Find a bin by its ID |
| 5 | Show all bins |
| 6 | Send a truck to the first urgent bin in the queue. Its fill becomes 0% and status Collected |
| 7 | Undo the last dispatch, the bin gets its old fill back |
| 8 | Show bins above an alert level, BST traversals (inorder, preorder, postorder), bubble sort, then search a fill % in the linked list and the BST |
| 9 | Show the urgent queue and the undo stack |
| 0 | Exit |

### Quick Example
1. Choose `1` and add bin `1`, zone `Downtown`, fill `50`
2. Choose `1` and add bin `2`, zone `Market`, fill `90`
3. Choose `9` to see bin 2 waiting in the queue
4. Choose `6` to send a truck to bin 2
5. Choose `7` to undo it

### Input Rules
- ID: number from 1 to 99999 (must be unique)
- Fill: number from 0 to 100
- Zone: one word without spaces (e.g. `NasrCity`)
- Wrong input (letters, negative numbers, out of range) shows an error and asks again
