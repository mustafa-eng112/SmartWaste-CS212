# Smart Waste Management System - Test Cases

All tests were run on the final version of the program.
Inputs are written in the order they are typed (menu choice first).

## Test Data

The normal cases run one after another in the same session, starting with these five bins:

| ID | Zone | Fill | Status |
|---|---|---|---|
| 101 | plaza | 50% | Normal |
| 102 | market | 90% | Urgent |
| 103 | sadatcity | 30% | Normal |
| 104 | maadi | 87% | Urgent |
| 105 | gardencity | 60% | Normal |

The edge and invalid input cases each start from an empty program.

## 1. Normal Cases

| ID | Test | Input | Expected Result | Actual Result | Screenshot | Outcome |
|---|---|---|---|---|---|---|
| TC01 | Add an urgent bin | 1 → id 102, zone market, fill 90 | Bin added with status Urgent and goes to the queue | "Bin added" | 2-add-bin.png | Pass |
| TC02 | Display all bins | 5 | All five bins printed with zone, fill and status | 101 plaza 50% Normal, 102 market 90% Urgent, 103 sadatcity 30% Normal, 104 maadi 87% Urgent, 105 gardencity 60% Normal | 3-display.png | Pass |
| TC03 | Search bin by ID | 4 → id 103 | Show bin 103 details | ID: 103, Zone: sadatcity, Fill: 30%, Status: Normal | 4-search.png | Pass |
| TC04 | Update bin fill | 2 → id 103, zone cadatcity, fill 100 → 5 | Status becomes Urgent and bin enters the queue | Bin 103: cadatcity, Fill: 100%, Status: Urgent | 5-update.png | Pass |
| TC05 | Queue order (FIFO) | 9 | Bins in the order they became urgent: 102, 104, 103 | Queue: 102 (90%), 104 (87%), 103 (100%), "Next truck goes to bin 102" | 6-queue.png | Pass |
| TC06 | Dispatch urgent bin | 6 → 9 | Truck goes to bin 102, bin 102 leaves the queue and is pushed on the stack | Queue: 104, 103, "Next truck goes to bin 104". Stack: Bin 102 (market) - 90%, "Undo will restore bin 102" | 7-dispatch.png | Pass |
| TC07 | Undo last dispatch | 7 → 4 → id 102 | Bin 102 goes back to 90% Urgent | "Undo done for bin 102", ID: 102, Fill: 90%, Status: Urgent | 8-undo.png | Pass |
| TC08 | BST alert and traversals | 8 → alert 80 | Bins >= 80% printed sorted by fill, then inorder, preorder and postorder | Alert: 104 (87%), 102 (90%), 103 (100%). Inorder: 50, 60, 87, 90, 100. Preorder: [101:50%] [103:100%] [104:87%] [105:60%] [102:90%]. Postorder: [105:60%] [102:90%] [104:87%] [103:100%] [101:50%] | 9-bst.png | Pass |
| TC09 | Delete bin | 3 → id 105 → 5 | Bin 105 removed, bins 101 to 104 remain | Bins 101, 102, 103, 104 printed | 10-delete.png | Pass |
| TC10 | Sort and search | 8 → alert 80 → search 50 | Bubble sort gives 50, 60, 87, 90, 100 and 50% is found in both searches | Sorted: 101, 105, 104, 102, 103. "List search: found bin 101 at 50%", "BST search: found bin 101 at 50%" | 11-sort-searching.png | Pass |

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
| TC18 | Search fill not in list | bin 50% → 8 → search 33 | Not found in both searches | "List search: not found", "BST search: not found" | Pass |
| TC19 | Delete first and last node | bins 1, 2, 3 → delete 1 → delete 3 → 5 | Only bin 2 left | Only Bin 2 displayed | Pass |
| TC20 | Update urgent bin to below 80% | bin 2 (85%) → 2 → fill 40 → 9 | Bin removed from queue | "Queue is empty" | Pass |
| TC21 | Update urgent bin and it stays urgent | bin 2 (85%) → 2 → fill 95 → 9 | Bin stays once in queue with new fill | Queue has Bin 2 - 95% only once | Pass |
| TC22 | Delete bin that is in the queue | bin 2 (85%) → 3 → id 2 → 6 | No truck sent to deleted bin | "No urgent bins" | Pass |
| TC23 | Undo after the bin was deleted | dispatch bin 2 → delete bin 2 → 7 | Undo refused | "Bin 2 was deleted, can't undo" | Pass |

## 3. Invalid Input Cases

| ID | Test | Input | Expected Result | Actual Result | Screenshot | Outcome |
|---|---|---|---|---|---|---|
| TC24 | Letters in menu | abc then 1 | Error message and ask again | "Invalid, enter number between 0 and 9", then option 1 runs | 12-invalidation.png | Pass |
| TC25 | Menu choice out of range | 15 | Error message and ask again | "Invalid, enter number between 0 and 9" | - | Pass |
| TC26 | Duplicate ID | 1 → id 101 (already exists) | Add refused | "This id already exists" | 12-invalidation.png | Pass |
| TC27 | Fill more than 100 | 1 → id 106, zone giza, fill 150 then 70 | 150 refused, 70 accepted | "Invalid, enter number between 0 and 100", then "Bin added" | 12-invalidation.png | Pass |
| TC28 | Negative fill | fill -5 then 30 | -5 refused, 30 accepted | Error message, then bin added with 30% | - | Pass |
| TC29 | Search ID that doesn't exist | 4 → id 99 | Not found message | "Bin not found" | - | Pass |
| TC30 | Delete ID that doesn't exist | bin 1 exists → 3 → id 99 | Not found message | "Bin not found" | - | Pass |
| TC31 | Update ID that doesn't exist | 2 → id 99 | Not found message | "Bin not found" | - | Pass |
| TC32 | ID = 0 | 1 → id 0 then 10 | 0 refused, 10 accepted | "Invalid, enter number between 1 and 99999", then bin 10 added | - | Pass |
| TC33 | Letters in ID | 1 → id ab then 11 | Refused, ask again | "Invalid, enter number between 1 and 99999", then bin 11 added | - | Pass |

## Summary

- Total test cases: 33
- Passed: 33
- Failed: 0
