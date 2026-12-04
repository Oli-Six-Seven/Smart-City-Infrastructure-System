# Smart City Infrastructure System - Technical Manual

**Course:** Data Structures - Milestone 3 Final Project  
**Instructor:** Sir Ebedo  
**Language / Standard:** C++17 (`g++ -std=c++17 -Wall -Wextra`)  

## Group Members and Roles

| Role | Member | Main files |
|---|---|---|
| Member 1: Project Leader / System Integration | Betita, Marry Jean M. | `main.cpp`, `common.h`, `common.cpp` |
| Member 2: Data Management Developer | Castillo, Arianne | `roads.cpp`, `facilities.cpp`, `emergency.cpp`, `utilities.cpp`, `requests.cpp` |
| Member 3: Algorithm Developer | Aboyme, Mylan Cristof P. | `search.cpp`, `sorting.cpp`, `algorithms.h` |
| Member 4: Memory & Pointer Developer | Beli, Jhon Rey B. | `memory.cpp`, the request linked list |
| Member 5: Matrix & Analytics Developer | Malabanan, Justine Lyle | `matrix.cpp`, `statistics.cpp` |
| Member 6: QA / Documentation / Technical Lead | Alvarez, Jerome Oliver | `tests/`, `docs/`, `screenshots/`, the GitHub repository and releases |

Every member studied the whole codebase so any member can explain any file during the oral defense.

---

## 1. Project Title

**Smart City Infrastructure System**

---

## 2. Project Description

City offices track many moving parts every day: road traffic, public buildings, emergency response teams, utility lines, and citizen complaints. When these records sit in separate notebooks or unlinked spreadsheets, staff cannot check city status quickly or see how zones connect to one another.

The Smart City Infrastructure System is a menu-driven C++17 console program that models these daily tasks in one place. It lets an operator add, view, update, delete, and search records across five core areas:

- Roads and traffic conditions (`Road`)
- Public facilities such as hospitals, schools, and evacuation centers (`Facility`)
- Emergency response units such as ambulances, fire trucks, and police patrols (`EmergencyUnit`)
- Water, power, and waste utilities (`Utility`)
- Citizen service requests (`ServiceRequest`)

The program also provides city-wide totals, dynamic traffic averages, a 4x4 zone connectivity matrix, a Search and Sort Center for roads, and a System Information screen with a live pointer demonstration. At startup, `seedSampleData` loads sample records and initial zone links so all reports, searches, sorts, and matrix tools work right away. All records stay in memory for the current run and reset when the program closes.

The codebase uses only standard C++17 features taught in the course: fixed arrays of structs, functions, pointers, `new`/`delete[]` dynamic memory, one singly linked list, a 2D array matrix, linear search, binary search, and three hand-written sorts. It avoids STL containers (`vector`, `map`), `<algorithm>`, templates, classes with inheritance, lambdas, and smart pointers so every student can trace and explain every line of code.

---

## 3. System Objectives

1. **Manage five city infrastructure domains in one console tool.** Provide complete Add, View All, Update, Delete, and Search by ID operations for roads, public facilities, emergency units, utilities, and citizen service requests.
2. **Apply core data structures cleanly for their strengths.** Store up to 50 records per module in fixed-size arrays of structs (`MAX_RECORDS = 50`), mirror request history in a singly linked list (`RequestNode`), analyze road traffic levels in a dynamic array (`new int[roadCount]`), and model four city zones in a 4x4 2D matrix (`MATRIX_SIZE = 4`).
3. **Demonstrate searching, sorting, and matrix operations without built-in shortcuts.** Implement linear search, binary search, Bubble Sort, Selection Sort, Insertion Sort, and 4x4 matrix multiplication from scratch so each step and Big-O cost can be traced by hand.
4. **Prevent bad input and memory leaks.** Route every user prompt through shared validation helpers in `common.cpp`, release every heap allocation with `delete` or `delete[]` followed by `nullptr`, and free the linked list before exiting.
5. **Organize the project for team maintenance and defense.** Separate struct contracts (`include/`) from module implementations (`src/`), verify behavior with 31 scripted tests (`tests/`), and document the system clearly.

---

## 4. System Architecture

The program starts in `main` (`src/main.cpp`). It declares the five module arrays, their five record counters, `RequestNode* requestHead = nullptr`, and the 4x4 `connectivityMatrix`. It calls `seedSampleData` once, then loops around `displayMainMenu` until the user chooses `[0] Exit`. Before returning `0`, `main` calls `freeRequestList` to release every linked list node.

```text
Main Menu (main.cpp: [1]-[8], [0])
  ├── [1] Road & Transportation Management   -> roadManagement (roads.cpp)
  ├── [2] Public Facility Management         -> facilityManagement (facilities.cpp)
  ├── [3] Emergency Service Management       -> emergencyManagement (emergency.cpp)
  ├── [4] Utility Monitoring                 -> utilityMonitoring (utilities.cpp)
  ├── [5] Citizen Service Requests           -> citizenServiceRequests (requests.cpp + memory.cpp)
  ├── [6] City Statistics                    -> cityStatistics (statistics.cpp)
  │     ├── [1] Statistics & Traffic Analysis -> showStatisticsReport -> analyzeTrafficDynamic
  │     └── [2] City Connectivity Matrix      -> matrixFeature (matrix.cpp)
  ├── [7] Search and Sort Records            -> searchAndSortCenter (sorting.cpp + search.cpp)
  └── [8] System Information                 -> systemInformation -> runPointerDemo (memory.cpp)
```

For the full block diagram, module connections, and data flow charts, see `docs/System_Architecture.pdf`.

### File Map

| Header (`include/`) | Source (`src/`) | Responsibility | Key Functions |
|---|---|---|---|
| `common.h` | `common.cpp` | Constants, all 6 structs, validated input, text helpers, seed data | `readInt`, `readPositiveInt`, `readIntInRange`, `readText`, `selectOption`, `inputEnded`, `toLowerStr`, `fitText`, `seedSampleData` |
| *(none)* | `main.cpp` | Program entry, main array storage, dashboard loop, exit cleanup | `displayMainMenu`, `main` |
| `roads.h` | `roads.cpp` | Module 1 CRUD and pointer-based road display | `roadManagement`, `findRoadById`, `readUniqueRoadId`, `deleteRoadAt`, `addRoad`, `viewRoads`, `updateRoad`, `deleteRoad`, `searchRoad`, `printRoadByPointer` |
| `facilities.h` | `facilities.cpp` | Module 2 CRUD for public facilities | `facilityManagement`, `findFacilityById`, `readUniqueFacilityId`, `deleteFacilityAt`, `addFacility`, `viewFacilities`, `updateFacility`, `deleteFacility`, `searchFacility`, `printFacilityRecord` |
| `emergency.h` | `emergency.cpp` | Module 3 CRUD for emergency response units | `emergencyManagement`, `findUnitById`, `readUniqueUnitId`, `deleteUnitAt`, `addUnit`, `viewUnits`, `updateUnit`, `deleteUnit`, `searchUnit`, `printUnitRecord` |
| `utilities.h` | `utilities.cpp` | Module 4 CRUD for city utilities | `utilityMonitoring`, `findUtilityById`, `readUniqueUtilityId`, `deleteUtilityAt`, `addUtility`, `viewUtilities`, `updateUtility`, `deleteUtility`, `searchUtility`, `printUtilityRecord` |
| `requests.h` | `requests.cpp` | Module 5 CRUD plus synchronized request linked list calls | `citizenServiceRequests`, `priorityToText`, `findRequestById`, `readUniqueRequestId`, `deleteRequestAt`, `addRequest`, `viewRequests`, `updateRequest`, `deleteRequest`, `searchRequest` |
| `algorithms.h` | `search.cpp` | Linear and binary search helpers on `Road` arrays | `linearSearchRoadById`, `linearSearchRoadByName`, `binarySearchRoadById`, `isSortedById` |
| `algorithms.h` | `sorting.cpp` | Three sorts and Search & Sort Center sub-menu | `swapRoads`, `bubbleSortById`, `selectionSortByName`, `insertionSortByCondition`, `conditionRank`, `runLinearSearchMenu`, `runBinarySearchMenu`, `searchAndSortCenter` |
| `matrix.h` | `matrix.cpp` | 4x4 zone connectivity matrix operations | `displayMatrix`, `updateMatrixConnection`, `checkZoneConnections`, `findMostConnectedZone`, `showTwoStepRoutes`, `matrixFeature` |
| `statistics.h` | `statistics.cpp` | City totals report and Statistics / Matrix sub-menu | `showStatisticsReport`, `cityStatistics` |
| `memory.h` | `memory.cpp` | Linked list operations, dynamic traffic array, pointer demo, System Info | `appendRequestNode`, `updateRequestNode`, `deleteRequestNodeById`, `displayRequestList`, `freeRequestList`, `analyzeTrafficDynamic`, `runPointerDemo`, `systemInformation` |

All user input across all modules goes through the helpers in `src/common.cpp` (`readInt`, `readPositiveInt`, `readIntInRange`, `readText`, and `selectOption`). No module reads from `cin` directly.

---

## 5. Data Structures Used

Each data structure in the system was picked to match the job it performs and the course requirements.

### 5.1 Structs (`include/common.h`)

A `struct` groups related fields of different types into one record so arrays and functions can pass a complete entity instead of five or six separate parallel arrays. Six structs are defined in `include/common.h`:

- **`Road`**: `id` (`int`), `name` (`string`), `location` (`string`), `trafficLevel` (`int`, 1 to 5 where 4 or higher counts as high traffic), `condition` (`string`: `"Good"`, `"Fair"`, or `"Poor"`).
- **`Facility`**: `id` (`int`), `name` (`string`), `type` (`string`), `location` (`string`), `capacity` (`int`), `status` (`string`: `"Open"`, `"Closed"`, or `"Under Maintenance"`).
- **`EmergencyUnit`**: `id` (`int`), `unitType` (`string`), `location` (`string`), `available` (`bool`), `responseStatus` (`string`: `"Idle"`, `"Responding"`, or `"Returning"`).
- **`Utility`**: `id` (`int`), `type` (`string`), `area` (`string`), `status` (`string`: `"Normal"`, `"Warning"`, or `"Outage"`), `usageLevel` (`int`, 1 to 5).
- **`ServiceRequest`**: `id` (`int`), `requester` (`string`), `category` (`string`), `location` (`string`), `priority` (`int`: 1 Low, 2 Medium, 3 High), `status` (`string`: `"Pending"`, `"In Progress"`, or `"Resolved"`).
- **`RequestNode`**: `data` (`ServiceRequest`) and `next` (`RequestNode*`), with a constructor `RequestNode(const ServiceRequest& req)` that copies `req` into `data` and sets `next = nullptr`.

**Why chosen:** Grouping fields into one struct keeps each record together in memory and makes sorting (`swapRoads`), deletion shifting, and table printing (`viewRoads`, `viewFacilities`, `viewUnits`, `viewUtilities`, `viewRequests`) simple to read and bug-free.

### 5.2 Fixed-Size Arrays of Structs (`src/main.cpp` and Modules 1-5)

In `main` (`src/main.cpp`), the program allocates five fixed-size arrays of length `MAX_RECORDS` (`50`), each paired with an integer counter:

- `Road roads[MAX_RECORDS]` with `roadCount` (used in `src/roads.cpp`, `src/search.cpp`, `src/sorting.cpp`, `src/statistics.cpp`, `src/memory.cpp`)
- `Facility facilities[MAX_RECORDS]` with `facilityCount` (used in `src/facilities.cpp`, `src/statistics.cpp`)
- `EmergencyUnit units[MAX_RECORDS]` with `unitCount` (used in `src/emergency.cpp`, `src/statistics.cpp`)
- `Utility utilities[MAX_RECORDS]` with `utilityCount` (used in `src/utilities.cpp`, `src/statistics.cpp`)
- `ServiceRequest requests[MAX_RECORDS]` with `requestCount` (used in `src/requests.cpp`, `src/statistics.cpp`)

All five modules follow the same array operations:
- **Traversal:** `viewRoads`, `viewFacilities`, `viewUnits`, `viewUtilities`, `viewRequests` loop from `0` to `count - 1`.
- **Insertion:** `addRoad`, `addFacility`, `addUnit`, `addUtility`, `addRequest` check `count >= MAX_RECORDS`, validate a unique ID, write at `arr[count]`, and increment `count`.
- **Updating:** `updateRoad`, `updateFacility`, `updateUnit`, `updateUtility`, `updateRequest` locate the index and overwrite the fields at `arr[index]` while keeping `id` unchanged.
- **Deletion (shift-left):** `deleteRoadAt`, `deleteFacilityAt`, `deleteUnitAt`, `deleteUtilityAt`, `deleteRequestAt` guard `index < 0 || index >= count`, shift `arr[i] = arr[i + 1]` from `index` to `count - 2`, and decrement `count`.
- **Searching:** `findRoadById`, `findFacilityById`, `findUnitById`, `findUtilityById`, `findRequestById` scan `0` to `count - 1` and return the index or `-1`.

**Why chosen:** Arrays provide constant-time `O(1)` index access (`roads[i]`) for sorting, binary search, and statistics loops without heap overhead, and 50 slots per module is enough for a city-office prototype.

### 5.3 Pointers (`src/memory.cpp` and `src/roads.cpp`)

Pointers hold memory addresses and allow indirect access to variables and structs:

- **Address Detective Demo (`runPointerDemo` in `src/memory.cpp`, called from `systemInformation`):** Declares `int activeModules = 5;` and `int *ptr = &activeModules;`. It prints the variable value, `&activeModules` (address-of operator), the address stored in `ptr`, and `*ptr` (dereference operator). It then executes `*ptr = 8;` and prints `activeModules` again to show that writing through `*ptr` updates the original variable directly.
- **Struct Pointer Access (`printRoadByPointer` in `src/roads.cpp`):** Accepts `const Road* roadPtr`, guards against `nullptr` (`if (roadPtr == nullptr) return;`), and reads fields with the arrow operator (`roadPtr->id`, `roadPtr->name`, `roadPtr->location`, `roadPtr->trafficLevel`, `roadPtr->condition`). It is called by `updateRoad`, `searchRoad`, `runLinearSearchMenu`, and `runBinarySearchMenu`.

**Why chosen:** Pointers show how addresses work in memory, avoid copying a `Road` struct just to print it, and serve as the foundation for dynamic memory and linked lists.

### 5.4 Dynamic Array (`analyzeTrafficDynamic` in `src/memory.cpp`)

In `showStatisticsReport` (`src/statistics.cpp`), road traffic metrics are calculated by `analyzeTrafficDynamic` (`src/memory.cpp`). When `roadCount > 0`, it allocates an exact-size integer array on the heap:

1. `int *trafficData = new int[roadCount];` allocates memory sized to the live `roadCount` rather than a fixed `50`.
2. A loop copies traffic levels using pointer arithmetic: `*(trafficData + i) = roads[i].trafficLevel;`.
3. A second loop computes `sum` and `maxTraffic` using `*(trafficData + 0)` and `*(trafficData + i)`, then calculates `avgTraffic = static_cast<double>(sum) / roadCount;`.
4. `delete[] trafficData;` frees the entire heap array, and `trafficData = nullptr;` prevents a dangling pointer.

**Why chosen:** A dynamic array matches the exact number of existing roads at runtime (`roadCount`) instead of wasting unused slots, and `delete[]` with `nullptr` ensures zero memory leaks after the report finishes.

### 5.5 Singly Linked List (`RequestNode` in `include/common.h`, `src/memory.cpp`, `src/requests.cpp`)

While `ServiceRequest requests[]` acts as the primary array store for statistics and indexed lookup, `RequestNode* requestHead` (declared in `main`) maintains a synchronized singly linked list of citizen service requests. It is managed by five functions in `src/memory.cpp`:

- `appendRequestNode(head, req)`: allocates `new RequestNode(req)` and walks with `current` to link it at the tail (or sets `head = newNode` when `head == nullptr`). Called by `seedSampleData` (`src/common.cpp`) and `addRequest` (`src/requests.cpp`).
- `updateRequestNode(head, id, updated)`: walks from `head` until `current->data.id == id` and overwrites `current->data`. Called by `updateRequest` (`src/requests.cpp`).
- `deleteRequestNodeById(head, id)`: handles an empty list, unlinks and deletes the head node if `head->data.id == id`, or stops at the previous node `current`, stores `temp = current->next`, sets `current->next = temp->next`, runs `delete temp;`, and sets `temp = nullptr;`. Called by `deleteRequest` (`src/requests.cpp`).
- `displayRequestList(head)`: walks `head` to `nullptr`, printing node number, request ID, requester, status, and the node's heap memory address (`current`). Called from option `[6]` in `citizenServiceRequests` (`src/requests.cpp`).
- `freeRequestList(head)`: loops `while (head != nullptr)`, saves `temp = head`, advances `head = head->next`, calls `delete temp`, and sets `temp = nullptr`. Called in `main` right before `return 0;`.

**Why chosen:** A singly linked list grows and shrinks one node at a time via `new` and `delete`, demonstrates dynamic node linking with `next` pointers, and matches the forward-only traversal needed for request history.

### 5.6 4x4 2D Matrix (`int connectivityMatrix[MATRIX_SIZE][MATRIX_SIZE]` in `src/main.cpp` and `src/matrix.cpp`)

The city is divided into four zones (`Z1`, `Z2`, `Z3`, `Z4`). `connectivityMatrix` is a 4x4 two-dimensional `int` array stored in row-major order, where `1` means a direct two-way road connects two zones and `0` means no direct link exists. `seedSampleData` (`src/common.cpp`) initializes links `Z1-Z2`, `Z1-Z3`, `Z2-Z3`, and `Z3-Z4` symmetrically.

`matrixFeature` (`src/matrix.cpp`) exposes five operations:
- `displayMatrix`: prints the 4x4 grid with aligned headers.
- `updateMatrixConnection`: validates `zoneA != zoneB` and sets both `[zoneA - 1][zoneB - 1]` and `[zoneB - 1][zoneA - 1]` to `0` or `1`.
- `checkZoneConnections`: scans row `zone - 1` to list connected zones and total links.
- `findMostConnectedZone`: sums every row to find which zone(s) have the highest number of connections.
- `showTwoStepRoutes`: multiplies the matrix by itself into a local `result[MATRIX_SIZE][MATRIX_SIZE]` grid.

**Why chosen:** An adjacency matrix represents zone-to-zone links cleanly in C++ (`matrix[row][col]`), supports `O(1)` link updates, and lets `showTwoStepRoutes` compute indirect routes with standard matrix multiplication.

---

## 6. Algorithms Used

All searching, sorting, and matrix algorithms are implemented manually in `src/search.cpp`, `src/sorting.cpp`, and `src/matrix.cpp`.

### 6.1 Linear Search (`src/search.cpp` and `src/sorting.cpp`)

Linear search is used in two places: by the module ID lookup functions (`findRoadById`, `findFacilityById`, `findUnitById`, `findUtilityById`, `findRequestById`) across all five CRUD modules, and by `linearSearchRoadById` and `linearSearchRoadByName` inside `runLinearSearchMenu` (`[7] Search and Sort Records` -> `[1] Linear Search`).

- **Steps (`linearSearchRoadById`):**
  1. Start at index `i = 0`.
  2. Compare `roads[i].id` with `targetId`.
  3. If they match, return `i` immediately.
  4. Otherwise increment `i` and repeat until `i == count`.
  5. If the loop finishes without a match, return `-1`.
- **Steps (`linearSearchRoadByName`):**
  1. Convert `targetName` to lowercase using `toLowerStr` (`src/common.cpp`).
  2. Scan `i = 0` to `count - 1`, converting `roads[i].name` with `toLowerStr` and checking for an exact match.
  3. Return `i` on the first match, or `-1` if not found.

Linear search works whether the array is sorted or unsorted, which is why it is used for all name searches and ID lookups in CRUD modules.

### 6.2 Binary Search (`binarySearchRoadById` in `src/search.cpp`, `runBinarySearchMenu` in `src/sorting.cpp`)

Binary search looks up a `Road` by `id` in `[7] Search and Sort Records` -> `[2] Binary Search`. Because binary search only works when IDs are in ascending order, `runBinarySearchMenu` first calls `isSortedById(roads, roadCount)`.

- If `roads` is already sorted by ID, `runBinarySearchMenu` searches `roads` directly.
- If `roads` is **not** sorted by ID, `runBinarySearchMenu` prints a notice, copies all elements into a temporary array `Road temp[MAX_RECORDS]`, sorts `temp` with `bubbleSortById(temp, roadCount)`, and runs `binarySearchRoadById` on `temp`. This keeps the user's current Name or Status display order intact while still giving accurate binary search results.

- **Steps (`binarySearchRoadById`):**
  1. Set `low = 0` and `high = count - 1`.
  2. While `low <= high`, compute `mid = low + (high - low) / 2`.
  3. If `roads[mid].id == targetId`, return `mid`.
  4. If `roads[mid].id < targetId`, discard the left half by setting `low = mid + 1`.
  5. Otherwise discard the right half by setting `high = mid - 1`.
  6. If `low > high`, return `-1`.

### 6.3 Bubble Sort by ID (`bubbleSortById` in `src/sorting.cpp`)

Selected from `[7] Search and Sort Records` -> `[3] Sort by ID (Bubble Sort)`. It orders `roads` from lowest `id` to highest `id`, then calls `viewRoads` to display the updated table.

- **Steps:**
  1. Run outer pass `i` from `0` to `count - 2`.
  2. Set `bool swapped = false;` at the start of the pass.
  3. Run inner loop `j` from `0` to `count - i - 2`.
  4. If `roads[j].id > roads[j + 1].id`, call `swapRoads(roads[j], roads[j + 1])` (a 3-line swap using a temporary `Road` struct) and set `swapped = true`.
  5. After the inner loop, if `!swapped`, `break` early because no swaps means the array is already sorted.

### 6.4 Selection Sort by Name (`selectionSortByName` in `src/sorting.cpp`)

Selected from `[7] Search and Sort Records` -> `[4] Sort by Name (Selection Sort)`. It sorts `roads` alphabetically (A to Z, case-insensitive) by `name`, then prints the table with `viewRoads`.

- **Steps:**
  1. For each position `i` from `0` to `count - 2`, assume `minIndex = i`.
  2. Scan `j` from `i + 1` to `count - 1`.
  3. Compare `toLowerStr(roads[j].name) < toLowerStr(roads[minIndex].name)`. If smaller, update `minIndex = j`.
  4. After the inner scan, if `minIndex != i`, call `swapRoads(roads[i], roads[minIndex])`.

### 6.5 Insertion Sort by Condition (`insertionSortByCondition` and `conditionRank` in `src/sorting.cpp`)

Selected from `[7] Search and Sort Records` -> `[5] Sort by Status (Insertion Sort)`. A plain alphabetical sort on `condition` would put `"Fair"` before `"Good"` and `"Poor"`. To sort by road condition severity instead, `conditionRank` maps `"good"` to `1`, `"fair"` to `2`, `"poor"` to `3` (and any unknown text to `4`).

- **Steps:**
  1. Start at `i = 1` (treating index `0` as a sorted prefix of length 1).
  2. Save `Road key = roads[i]` and `int keyRank = conditionRank(key.condition)`.
  3. Set `j = i - 1`. While `j >= 0` and `conditionRank(roads[j].condition) > keyRank`, shift `roads[j + 1] = roads[j]` one slot right and decrement `j`.
  4. Place `roads[j + 1] = key` into the opened gap.
  5. Repeat through `i = count - 1`, then call `viewRoads`.

### 6.6 Matrix Multiplication for Two-Step Routes (`showTwoStepRoutes` in `src/matrix.cpp`)

Selected from `[6] City Statistics` -> `[2] City Connectivity Matrix` -> `[5] Show Two-Step Routes`. Multiplying the 4x4 adjacency matrix `M` by itself computes `M * M`, where cell `result[i][j]` equals the number of paths from Zone `i + 1` to Zone `j + 1` that pass through exactly one intermediate zone `k + 1`.

- **Steps:**
  1. Loop `i` from `0` to `MATRIX_SIZE - 1` (start zone).
  2. Loop `j` from `0` to `MATRIX_SIZE - 1` (destination zone) and set `result[i][j] = 0`.
  3. Loop `k` from `0` to `MATRIX_SIZE - 1` (middle zone) and add `matrix[i][k] * matrix[k][j]` to `result[i][j]`.
  4. Print the `4x4` `result` table with `Z1..Z4` headers and explain what each count means.

For example, with the seed connections (`Z1-Z2`, `Z1-Z3`, `Z2-Z3`, `Z3-Z4`), `Z1` can reach `Z4` in two steps in 1 way (`Z1 -> Z3 -> Z4`), and `Z3` has 3 ways to leave and return to `Z3` in two steps (`Z3 -> Z1 -> Z3`, `Z3 -> Z2 -> Z3`, `Z3 -> Z4 -> Z3`).

---

## 7. Big-O Analysis

In the table below, `n` is the number of records in a module array (`n <= 50`), and `m` is the number of zones in the connectivity matrix (`m = 4`, `MATRIX_SIZE = 4`).

| Operation | Algorithm | Time | Space |
|---|---|---|---|
| View all records / Statistics totals | Sequential array traversal (`for` loop) | `O(n)` | `O(1)` |
| Add record (array) | Unique-ID linear check + insert at `arr[count]` | `O(n)` | `O(1)` |
| Update record by ID | Linear scan (`findRoadById`, etc.) + overwrite | `O(n)` | `O(1)` |
| Delete record by ID | Linear scan + shift-left (`deleteRoadAt`, etc.) | `O(n)` | `O(1)` |
| Linear Search (by ID or Name) | Sequential scan (`linearSearchRoadById` / `Name`) | `O(n)` | `O(1)` |
| Binary Search (by ID, sorted array) | Divide-and-conquer (`binarySearchRoadById`) | `O(log n)` | `O(1)` (`O(n)` if temporary copy + sort runs first) |
| Sort by ID | Bubble Sort with `swapped` flag (`bubbleSortById`) | `O(n^2)` worst/avg, `O(n)` best | `O(1)` |
| Sort by Name | Selection Sort (`selectionSortByName`) | `O(n^2)` | `O(1)` |
| Sort by Condition | Insertion Sort (`insertionSortByCondition`) | `O(n^2)` worst/avg, `O(n)` best | `O(1)` |
| Dynamic traffic analysis | `new int[n]` copy + pointer loop + `delete[]` | `O(n)` | `O(n)` |
| Linked list append / update / delete / free | Head-to-tail pointer walk (`RequestNode`) | `O(n)` | `O(1)` per operation (`O(n)` total list) |
| Matrix display / Most connected zone | Nested `m x m` loops (`displayMatrix`, `findMostConnectedZone`) | `O(m^2)` | `O(1)` |
| Matrix row check | Single `m`-element row scan (`checkZoneConnections`) | `O(m)` | `O(1)` |
| Matrix add/update edge | Direct 2D index write (`updateMatrixConnection`) | `O(1)` | `O(1)` |
| Two-step routes (matrix multiplication) | Triple nested loop (`showTwoStepRoutes`, `m = 4` zones) | `O(m^3)` (64 operations for `m = 4`) | `O(m^2)` (local `4x4` `result` grid) |

Our three sorts (`bubbleSortById`, `selectionSortByName`, and `insertionSortByCondition`) all have `O(n^2)` worst-case time complexity, which is completely practical here because each module holds at most `MAX_RECORDS = 50` records (`50^2 = 2,500` simple comparisons, taking less than a millisecond). Using `O(n^2)` sorts keeps each function to roughly 10-15 lines with zero extra heap memory (`O(1)` space), making them straightforward to trace during the defense. In class, we also studied **Merge Sort** (`O(n log n)` worst-case time, `O(n)` extra space) and **Quick Sort** (`O(n log n)` average time, `O(n^2)` worst case); if the system grew to thousands of city records, replacing our `O(n^2)` sorts with Merge Sort or Quick Sort would be the right upgrade.

---

## 8. Testing

Testing is automated through 31 scripted input files stored in `tests/` (`tc01_add_road.txt` through `tc31_empty_requests.txt`). Each script is run from PowerShell by piping its lines into the compiled executable:

```powershell
Get-Content tests\tc01_add_road.txt | .\smart_city.exe
```

These 31 scripts cover CRUD across all five modules, duplicate ID checks, missing IDs, empty-list guards, full-array bounds (`50` records), linear and binary search, all three sorts, 4x4 matrix updates and two-step routes, statistics on empty and populated arrays, linked-list deletion at head/tail/only-node, System Info pointer output, invalid letters/mixed input (`1abc`), zero/negative IDs, and mid-menu EOF exit. For full input/output tables, edge-case coverage, and individual verdicts, see `docs/Test_Report.pdf`.

Below are the four core demonstration cases from the project specification:

| Test Case | Input | Expected Output | Result |
|---|---|---|---|
| Add Road | Road #101 | Record added | PASS |
| Search Road | #101 | Road displayed | PASS |
| Delete Road | #101 | Record removed | PASS |
| Sort Roads | Multiple records | Sorted records | PASS |

---

## 9. Challenges and Solutions

During integration and peer code audit of the group's first drafts, six major problems blocked compilation or broke project rules. Each was resolved before final testing:

1. **Struct field mismatches across member drafts.** Member 2's initial CRUD code used different struct definitions than Member 1's canonical design: `Road` used `int length` instead of `string condition`, `Facility` omitted `capacity`, `EmergencyUnit` used `unitName` and string `availability` instead of `unitType`, `bool available`, and `responseStatus`, `Utility` used `utilityName` and `location` instead of `type` and `area`, and `ServiceRequest` omitted `priority` and used different text field names.  
   **Solution:** Locked one shared set of structs in `include/common.h` and updated every module in `src/` to include `common.h` and use the exact canonical field names and types.

2. **Templates, `<algorithm>`, and plain `int` array sorting.** Member 2 wrote `template <typename T>` functions for searching and deleting records, while Member 3 included `<algorithm>` (`std::swap`) and implemented Linear Search, Binary Search, and Bubble Sort only on a hardcoded `int` array instead of `Road` records. Member 1's draft also included an unused `ZoneTreeNode` binary tree struct outside the project scope.  
   **Solution:** Removed all templates, `<algorithm>`, and `ZoneTreeNode`. Replaced them with plain per-module helpers (`findRoadById`, `deleteRoadAt`, and equivalents in the other four modules), a manual 3-line `swapRoads` function, and full `Road`-struct versions of Linear Search, Binary Search, Bubble Sort, Selection Sort, and Insertion Sort in `src/search.cpp` and `src/sorting.cpp`.

3. **Unreachable matrix and conflicting main menu (`[9]`).** Member 1 declared `connectivityMatrix` in `main` without calling `matrixFeature`, while Member 5 added `[9] City Connectivity Matrix` to a separate `main` menu, breaking the required `[1]`-`[8]` and `[0]` dashboard layout. Member 5's `cityStatistics` also omitted the `Utility` array.  
   **Solution:** Dropped duplicate `main` drivers from Members 2, 3, and 5, kept `displayMainMenu` strictly at `[1]`-`[8]` and `[0]`, placed `matrixFeature` inside `cityStatistics` (`[6] City Statistics` -> `[2] City Connectivity Matrix`), and added `Utility utilities[], int utilityCount` to `showStatisticsReport` and `cityStatistics`.

4. **Missing pointer, dynamic memory, and System Information code.** Member 4's first draft contained no code for pointers, `new[]`/`delete[]`, or `RequestNode`, and Member 6's `systemInformation` function was empty.  
   **Solution:** Implemented `src/memory.cpp` from scratch with `runPointerDemo` (Address Detective), `analyzeTrafficDynamic` (`new int[roadCount]`, pointer arithmetic `*(trafficData + i)`, `delete[] trafficData`, `trafficData = nullptr`), all five `RequestNode` functions, and `systemInformation`, and added `printRoadByPointer` in `src/roads.cpp`.

5. **Infinite loop on letters, mixed input (`1abc`), and piped EOF hangs.** Raw `cin >>` calls in Member 3's menu caused infinite error loops when letters were entered, and Member 1's early `readInt` accepted trailing garbage like `"1abc"` and looped forever when an input stream reached end-of-file (EOF).  
   **Solution:** Built `readLine`, `trimText`, `isWholeNumber`, `readInt`, `readPositiveInt`, `readIntInRange`, `readText`, `selectOption`, and `inputEnded` in `src/common.cpp` using `std::getline`. Every module now routes input through these helpers, rejects non-digits or blank strings, and exits cleanly when `inputEnded()` becomes true.

6. **Keeping the linked list synchronized with the array and freeing memory on exit.** Member 2's initial `citizenServiceRequests` did not accept `requestHead`, so adding, updating, or deleting a record in `requests[]` left `requestHead` stale, and `main` had an unimplemented exit cleanup TODO that leaked heap nodes.  
   **Solution:** Updated `citizenServiceRequests`, `addRequest`, and `deleteRequest` to take `RequestNode*& requestHead` (and `updateRequest` to take `RequestNode* requestHead`), calling `appendRequestNode`, `updateRequestNode`, and `deleteRequestNodeById` alongside every array change, and added `freeRequestList(requestHead)` in `main` before `return 0;`.

---

## 10. Conclusion

Building the Smart City Infrastructure System showed the group how individual data structures fit together inside one working program. Fixed arrays of structs made indexed lookups, sorting, and tabular reports fast and clear. Pointers and `new[]`/`delete[]` let us analyze traffic levels at runtime without wasting unused memory and forced us to pair every allocation with `delete` or `delete[]` and `nullptr`. Maintaining `RequestNode` beside `ServiceRequest requests[]` gave us hands-on practice keeping two structures consistent across adds, updates, deletes, and program shutdown. Finally, organizing the codebase into `include/` headers and `src/` modules, auditing each other's drafts, and running 31 scripted tests taught us how shared contracts, strict input validation, and clear Big-O tradeoffs turn separate student snippets into a reliable console application.

---

## References

Course lecture decks (Data Structures):

1. *Linear Architecture & Peer Code Audit*: unit-test tables, edge cases, Big-O classes, refactoring, and review checklists.
2. *Multi-Dimensional Arrays & Matrices*: 2D arrays, row-major storage, and matrix multiplication for two-step routes.
3. *Static Arrays & Traversal Operations* (Sir Ebedo): CRUD operations on arrays, shift-left deletion, linear search, and complexity tables.
4. *C++ Pointers & Memory Allocation*: `&`, `*`, `new`/`delete[]`, `nullptr`, pointer arithmetic, and preventing memory leaks.
5. *Singly, Doubly & Circular Linked Lists*: node design, `head` traversal, and insertion/deletion using `current` and `temp`.
6. *Advanced Sorting Algorithms: Merge Sort and Quick Sort*: Big-O comparison explaining why `O(n^2)` sorts remain practical for 50 records.
7. *Orientation & Introduction to ADTs*: compile vs. runtime errors and Git workflow.

Note: The course lecture decks *Stacks & Memory: Stack ADT Implementation Using Dynamic Arrays* and *Trees & Binary Traversals in C++* were also reviewed and considered (such as using a stack for undo or a `ZoneTreeNode` binary tree), but were intentionally left out so the system matches the project overview and stays focused on the required structures.
