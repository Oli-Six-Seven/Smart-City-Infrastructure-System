# Smart City Infrastructure System: Test Report

Data Structures - Milestone 3 Final Project

## How the tests were run

- Compiler: g++ 16.2.0 (WinLibs, MinGW-w64 UCRT), C++17.
- Build: the command in `README.md`, with `-Wall -Wextra`. Result: zero errors and zero warnings.
- Each test case has an input script in `tests/` (one answer per line). The script is piped into the program, for example `Get-Content tests\tc01_add_road.txt | .\smart_city.exe`.
- Every run starts from the same sample data: roads 103, 101, 104, 102 (in that order), facilities 201-203, emergency units 301-303, utilities 401-403 and service requests 501-503.
- The Actual column below was copied from the real program output of each run. All 31 runs ended normally (exit code 0).

## Summary

| Group | Cases | PASS | FAIL |
|---|---|---|---|
| Professor's examples | 4 | 4 | 0 |
| Record modules (CRUD) | 11 | 11 | 0 |
| Linked list | 4 | 4 | 0 |
| Search and sort | 5 | 5 | 0 |
| Statistics, matrix and pointers | 6 | 6 | 0 |
| Edge cases | 9 | 9 | 0 |
| **Total** | **39** | **39** | **0** |

Some scripts cover more than one case (for example `tc07` checks search, update and delete with an unknown ID), so there are more cases than scripts.

## 1. Professor's examples

| No. | Test Case | Input | Expected Output | Actual Output | Status |
|---|---|---|---|---|---|
| 1 | Add Road | Road #105 "Ortigas Ave", Zone 2, traffic 4, Fair (`tc01`) | Record added | `Record added successfully.` Road 105 shows at the end of the list | PASS |
| 2 | Search Road | Road #104 (`tc06`) | Road displayed | Road Details for 104, Commonwealth Ave, Zone 3, Traffic 4/5, Poor | PASS |
| 3 | Delete Road | Road #101 (`tc05`) | Record removed | `Record deleted successfully.` List shows 103, 104, 102 | PASS |
| 4 | Sort Roads | Multiple records, Bubble Sort by ID (`tc20`) | Sorted records | `Roads sorted by ID using Bubble Sort.` Order 101, 102, 103, 104 | PASS |

## 2. Record modules (CRUD)

| No. | Test Case | Input | Expected Output | Actual Output | Status |
|---|---|---|---|---|---|
| 5 | View all roads | Roads, View All (`tc02`) | Table of the 4 sample roads | Table with 103, 101, 104, 102 and aligned columns | PASS |
| 6 | Update road | Road 101: traffic 5, Good (`tc04`) | Record updated | `Record updated successfully.` Row shows 101, Roxas Boulevard, 5/5, Good | PASS |
| 7 | Search unknown ID | Road 999 (`tc07`) | Not found message | `Record not found.` | PASS |
| 8 | Update unknown ID | Road 999 (`tc07`) | Not found message | `Record not found.` | PASS |
| 9 | Delete unknown ID | Road 999 (`tc07`) | Not found message, nothing removed | `Record not found.` List still has 4 roads | PASS |
| 10 | Add facility | 204, Quezon Memorial Park, Park, Zone 4, 800, Open (`tc08`) | Record added | `Record added successfully.` Row 204 shown as Open | PASS |
| 11 | Add emergency unit | 304, Fire Station 5, Zone 4, Yes, Idle (`tc09`) | Record added | `Record added successfully.` Row 304 shown as Yes, Idle | PASS |
| 12 | Update utility | 402: status Normal, usage 2 (`tc10`) | Record updated | `Record updated successfully.` Row shows 402, Normal, 2/5 | PASS |
| 13 | Add request | 504, Pedro Cruz, Garbage Pickup, Zone 4, Medium (`tc11`) | Added to the array and the linked list | `Record added successfully.` 504 in View All and as the last node in the history | PASS |
| 14 | Update request | 501: priority High, status Resolved (`tc12`) | Updated in the array and the linked list | `Record updated successfully.` 501 shows Resolved in both views | PASS |
| 15 | Delete down to empty | Delete 103, 101, 104, 102 one by one (`tc15`) | Each delete works; empty list message at the end | 4 x `Record deleted successfully.`, then `No records found.` | PASS |

## 3. Linked list (request history)

| No. | Test Case | Input | Expected Output | Actual Output | Status |
|---|---|---|---|---|---|
| 16 | Delete first node | Delete request 501 (`tc13`) | Head moves to 502 | History shows nodes 502, 503. `Total nodes in list: 2` | PASS |
| 17 | Delete last node | Delete request 503 (`tc14`) | List ends at 502 | History shows nodes 501, 502 | PASS |
| 18 | Append node | Add request 504 (`tc11`) | New node at the tail | History shows 501, 502, 503, 504 with a memory address for each node | PASS |
| 19 | Free on exit | Choose `[0] Exit` in any test | All nodes freed, normal exit | `Goodbye!` printed, exit code 0 in all 31 runs | PASS |

## 4. Search and sort

| No. | Test Case | Input | Expected Output | Actual Output | Status |
|---|---|---|---|---|---|
| 20 | Linear search by ID and name | ID 104, then name `katipunan ave`, then `Unknown Road` (`tc18`) | 104 found; 102 found without matching case; last one not found | Road 104 shown; road 102 Katipunan Ave shown; `Record not found.` | PASS |
| 21 | Binary search | ID 102, then 999 (`tc19`) | Sorts a temporary copy, finds 102; 999 not found; list order unchanged | Message `Sorting a temporary copy by ID...`, 102 shown, then `Record not found.` View All still shows 103, 101, 104, 102 | PASS |
| 22 | Bubble Sort | Sort by ID (`tc20`) | 101, 102, 103, 104 | 101, 102, 103, 104 | PASS |
| 23 | Selection Sort | Sort by name (`tc21`) | Commonwealth, EDSA, Katipunan, Roxas | 104, 103, 102, 101 (alphabetical by name) | PASS |
| 24 | Insertion Sort | Sort by condition (`tc22`) | Good, Good, Fair, Poor | 101 Good, 102 Good, 103 Fair, 104 Poor | PASS |

## 5. Statistics, matrix and pointers

| No. | Test Case | Input | Expected Output | Actual Output | Status |
|---|---|---|---|---|---|
| 25 | Statistics report | City Statistics, option 1 (`tc16`) | Counts from loops; average and maximum traffic from the dynamic array | Total Roads 4, High-Traffic 2, Poor 1, Open Facilities 2, Available Units 2, Average Traffic 3.50, Maximum Traffic 5 | PASS |
| 26 | Matrix update | Link Z2 and Z4 (`tc23`) | Both cells set to 1 | `Connection between Z2 and Z4 set to 1.` | PASS |
| 27 | Zone check and most connected | Check Z4; most connected (`tc23`) | Z4 links to Z2 and Z3; Z2 and Z3 tie at 3 | `Zone 4 is connected to: Z2, Z3 (Total: 2)`; `Most connected zone(s) with 3 connection(s): Z2, Z3` | PASS |
| 28 | Two-step routes | Matrix option 5 (`tc24`) | Matrix times itself | Rows: Z1 `2 1 1 1`, Z2 `1 2 1 1`, Z3 `1 1 3 0`, Z4 `1 1 0 1` (checked by hand) | PASS |
| 29 | Self link refused | Zone 2 to zone 2, then zone 9 (`tc25`) | Self link and out-of-range zone refused | `A zone cannot link to itself.`; `Invalid input. Please enter a number from 1 to 4.` | PASS |
| 30 | Pointer demo | System Information (`tc26`) | Value, address, dereference, change through pointer | Value read through `*ptr` is 5, then the value changes through `*ptr`; addresses printed | PASS |

## 6. Edge cases

| No. | Test Case | Input | Expected Output | Actual Output | Status |
|---|---|---|---|---|---|
| 31 | 0 records: statistics | Delete all roads, then statistics and sort (`tc17`) | No divide by zero; clear message | Total Roads 0, `No road data for traffic analysis.`; sort shows `No records found.` | PASS |
| 32 | 1 record | Delete until one road is left, then view (`tc15`) | One row shown, then empty after the last delete | One row (102), then `No records found.` | PASS |
| 33 | Full at 50 | Add 46 roads (4 + 46 = 50), then one more (`tc28`) | Refused before asking for details | 46 x `Record added successfully.`, then `The list is full (50 records). Cannot add more.` | PASS |
| 34 | Zero and negative ID | ID `0`, then `-5`, then 109 (`tc30`) | Both refused, 109 accepted | 2 x `Invalid input. Please enter a number greater than 0.`, then `Record added successfully.` | PASS |
| 35 | Duplicate ID | Add road with ID 101, then 106 (`tc03`) | 101 refused, 106 accepted | `ID already exists. Please enter a different ID.`, then `Record added successfully.` | PASS |
| 36 | Letters and mixed input | `abc`, `1abc` at the menu (`tc27`) | Refused, menu shown again | `Invalid input. Please enter a whole number.` (no infinite loop) | PASS |
| 37 | Blank and out of range | Blank name, menu `99` and `-1`, traffic `9` and `x` (`tc27`) | Each one refused with its own message | `This field cannot be blank.`, `from 0 to 8.`, `from 1 to 5.`, `whole number.`; road 107 then added | PASS |
| 38 | Input ends mid-menu | Script stops while adding road 108 (`tc29`) | Program closes safely, no endless loop | `[Input ended. Closing the program safely.]`, then the menus close and `Goodbye!` | PASS |
| 39 | Empty request list | Delete requests 501, 502 and 503, then Update and Delete (`tc31`) | Refused before asking for an ID | 3 x `Record deleted successfully.`, then 2 x `No records found.`; history shows `The request history list is empty.` | PASS |

## Result

All 39 cases passed on the final build. No case failed in this run. Option `[5]` of the Search & Sort Center uses the label "Sort by Status" from the project overview. For roads, the status is the road condition (Good, Fair, Poor), and the output line says so.

## Limits

- Data is kept in memory only and resets on every run, as the project scope allows.
- The tests check the console text. They do not measure speed.
