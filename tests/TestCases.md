# Smart Waste Management System - Test Cases

All tests were run on the final version of the program.
Inputs are written in the order they are typed (menu choice first).

## 1. Normal Cases

| ID | Test | Input | Expected Result | Actual Result | Outcome |
|---|---|---|---|---|---|
| TC01 | Add a normal bin | 1 → id 1, zone Downtown, fill 50 | Bin added with status Normal | "Bin added", status: Normal | Pass |
| TC02 | Add an urgent bin | 1 → id 2, zone Market, fill 85 → 9 | Bin added and goes to the queue | "Bin added", queue shows Bin 2 (Market) - 85% | Pass |
| TC03 | Search bin by ID | 4 → id 1 | Show bin 1 details | ID: 1, Zone: Downtown, Fill: 50%, Normal | Pass |
| TC04 | Update bin fill | 2 → id 1, zone Downtown, fill 90 → 9 | Status becomes Urgent and bin enters the queue | "Bin updated", queue shows Bin 1 - 90% | Pass |
| TC05 | Delete bin | 3 → id 1 → 5 | Bin removed from the list | "Bin deleted", then "No bins yet" | Pass |
| TC06 | Display all bins | add bins 1 and 2 → 5 | Both bins printed | Bin 1 (Normal) and Bin 2 (Urgent) printed | Pass |
| TC07 | Dispatch urgent bin | add bin 2 (85%) → 6 → 4 → id 2 | Truck sent, fill becomes 0, status Collected | "Truck sent to bin 2", Fill: 0%, Collected | Pass |
| TC08 | Undo last dispatch | dispatch bin 2 → 7 → 4 → id 2 | Bin goes back to 85% Urgent | "Undo done for bin 2", Fill: 85%, Urgent | Pass |
| TC09 | Queue order (FIFO) | add bin 2 (85%) then bin 3 (95%) → 6 → 9 | First added bin is dispatched first | Truck sent to bin 2, queue has bin 3, stack has bin 2 | Pass |
| TC10 | Alert, traversals, sort and search | bins 50%, 85%, 20% → 8 → alert 70 → search 50 | Alert shows 85% bin, sorted ascending, 50% found | Alert: Bin 2; sorted 20, 50, 85; both searches found bin 1 | Pass |

## 2. Edge Cases

| ID | Test | Input | Expected Result | Actual Result | Outcome |
|---|---|---|---|---|---|
| TC11 | Display with no bins | 5 | Message that list is empty | "No bins yet" | Pass |
| TC12 | Dispatch with empty queue | 6 | Message no urgent bins | "No urgent bins" | Pass |
| TC13 | Undo with empty stack | 7 | Message nothing to undo | "Nothing to undo" | Pass |
| TC14 | Fill exactly 80% | 1 → id 4, fill 80 | Status Urgent (80 is the limit) | Status: Urgent | Pass |
| TC15 | Fill 79% | 1 → id 5, fill 79 | Status Normal | Status: Normal | Pass |
| TC16 | Fill 0% and 100% | 1 → id 6 fill 0, id 7 fill 100 | Both accepted | Bin 6 Normal, Bin 7 Urgent | Pass |
| TC17 | Option 8 with no bins | 8 | Message no bins | "No bins yet" | Pass |
| TC18 | Search fill not in list | bin 50% → 8 → search 33 | Not found in both searches | "Binary search: not found", "BST search: not found" | Pass |
| TC19 | Delete first and last node | bins 1, 2, 3 → delete 1 → delete 3 → 5 | Only bin 2 left | Only Bin 2 displayed | Pass |
| TC20 | Update urgent bin to below 80% | bin 2 (85%) → 2 → fill 40 → 9 | Bin removed from queue | "Queue is empty" | Pass |
| TC21 | Update urgent bin and it stays urgent | bin 2 (85%) → 2 → fill 95 → 9 | Bin stays once in queue with new fill | Queue has Bin 2 - 95% only once | Pass |
| TC22 | Delete bin that is in the queue | bin 2 (85%) → 3 → id 2 → 6 | No truck sent to deleted bin | "No urgent bins" | Pass |
| TC23 | Undo after the bin was deleted | dispatch bin 2 → delete bin 2 → 7 | Undo refused | "Bin 2 was deleted, can't undo" | Pass |

## 3. Invalid Input Cases

| ID | Test | Input | Expected Result | Actual Result | Outcome |
|---|---|---|---|---|---|
| TC24 | Letters in menu | abc | Error message and ask again | "Invalid, enter number between 0 and 9" | Pass |
| TC25 | Menu choice out of range | 15 | Error message and ask again | "Invalid, enter number between 0 and 9" | Pass |
| TC26 | Duplicate ID | add id 1 twice | Second add refused | "This id already exists" | Pass |
| TC27 | Fill more than 100 | fill 150 then 60 | 150 refused, 60 accepted | Error message, then bin added with 60% | Pass |
| TC28 | Negative fill | fill -5 then 30 | -5 refused, 30 accepted | Error message, then bin added with 30% | Pass |
| TC29 | Search ID that doesn't exist | 4 → id 99 | Not found message | "Bin not found" | Pass |
| TC30 | Delete ID that doesn't exist | bin 1 exists → 3 → id 99 | Not found message | "Bin not found" | Pass |
| TC31 | Update ID that doesn't exist | 2 → id 99 | Not found message | "Bin not found" | Pass |
| TC32 | ID = 0 | 1 → id 0 then 10 | 0 refused, 10 accepted | Error message, then bin 10 added | Pass |
| TC33 | Letters in ID | 1 → id ab then 11 | Refused, ask again | Error message, then bin 11 added | Pass |

## Summary

- Total test cases: 33
- Passed: 33
- Failed: 0
