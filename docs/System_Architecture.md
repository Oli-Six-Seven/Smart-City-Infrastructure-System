# System Architecture: Smart City Infrastructure System

The Smart City Infrastructure System is a C++17 console application that tracks city roads, public facilities, emergency units, utilities, and citizen service requests in memory. Execution starts in `src/main.cpp`, which seeds sample records and runs a main menu loop that dispatches to eight modules organized across headers in `include/` and implementations in `src/`. All records are held in fixed-size struct arrays (`MAX_RECORDS = 50`), paired with a singly linked list (`RequestNode`) for citizen request history, a `4x4` zone connectivity matrix, and a temporary dynamic `int` array for traffic calculations. Every module reads user input only through the validation helpers in `src/common.cpp`.

## Module Diagram

```mermaid
flowchart LR
    MAIN["main.cpp (main menu)"]
    COMMON["common.cpp (input helpers, seedSampleData)"]

    M1["[1] roadManagement (roads.cpp)"]
    M2["[2] facilityManagement (facilities.cpp)"]
    M3["[3] emergencyManagement (emergency.cpp)"]
    M4["[4] utilityMonitoring (utilities.cpp)"]
    M5["[5] citizenServiceRequests (requests.cpp)"]
    M6["[6] cityStatistics (statistics.cpp)"]
    M7["[7] searchAndSortCenter (sorting.cpp)"]
    M8["[8] systemInformation (memory.cpp)"]

    STAT["showStatisticsReport (statistics.cpp)"]
    MAT["matrixFeature (matrix.cpp)"]
    SRCH["search.cpp (linear and binary search)"]
    RHELP["roads.cpp (viewRoads, printRoadByPointer)"]
    MEMLL["memory.cpp (request linked list)"]
    MEMDYN["memory.cpp (analyzeTrafficDynamic)"]
    PDEMO["runPointerDemo (memory.cpp)"]

    MAIN --> M1
    MAIN --> M2
    MAIN --> M3
    MAIN --> M4
    MAIN --> M5
    MAIN --> M6
    MAIN --> M7
    MAIN --> M8

    M5 --> MEMLL
    M6 --> STAT
    M6 --> MAT
    STAT --> MEMDYN
    M7 --> SRCH
    M7 --> RHELP
    M8 --> PDEMO

    MAIN -.-> COMMON
    M1 -.-> COMMON
    M2 -.-> COMMON
    M3 -.-> COMMON
    M4 -.-> COMMON
    M5 -.-> COMMON
    M6 -.-> COMMON
    M7 -.-> COMMON
    MEMLL -.-> COMMON
```

```text
main.cpp (displayMainMenu, main)
├── common.cpp (seedSampleData, input helpers, text helpers)  <-- used by all modules
├── [1] roadManagement (roads.cpp)
├── [2] facilityManagement (facilities.cpp)
├── [3] emergencyManagement (emergency.cpp)
├── [4] utilityMonitoring (utilities.cpp)
├── [5] citizenServiceRequests (requests.cpp)
│   └── memory.cpp (appendRequestNode, updateRequestNode, deleteRequestNodeById, displayRequestList)
├── [6] cityStatistics (statistics.cpp)
│   ├── showStatisticsReport (statistics.cpp)
│   │   └── analyzeTrafficDynamic (memory.cpp)
│   └── matrixFeature (matrix.cpp)
├── [7] searchAndSortCenter (sorting.cpp)
│   ├── search.cpp (linearSearchRoadById, linearSearchRoadByName, binarySearchRoadById, isSortedById)
│   └── roads.cpp (viewRoads, printRoadByPointer)
└── [8] systemInformation (memory.cpp)
    └── runPointerDemo (memory.cpp)
```

## Data Flow

1. The program starts in `main()` (`src/main.cpp`).
2. `main()` allocates the five fixed-size record arrays (`roads`, `facilities`, `units`, `utilities`, `requests`), five integer count variables initialized to `0`, a `RequestNode* requestHead` pointer initialized to `nullptr`, and the `4x4` `connectivityMatrix` array.
3. `main()` calls `seedSampleData(...)` (`src/common.cpp`), which fills initial records into all five arrays, appends matching nodes to `requestHead` via `appendRequestNode`, and sets the initial connections in `connectivityMatrix`.
4. The `do...while` menu loop calls `displayMainMenu()`, reads a choice (`0` to `8`) with `readIntInRange`, and passes the needed arrays by pointer and counts by reference (`int&`) into the selected module function (`requestHead` is passed by pointer reference `RequestNode*&` to `citizenServiceRequests`).
5. Inside every module, all user input goes through helpers in `src/common.cpp` (`readInt`, `readPositiveInt`, `readIntInRange`, `readText`, `selectOption`, and `inputEnded`) so invalid numbers, blank strings, and end-of-input are handled in one place.
6. When the user selects `[0] Exit` or input ends, the loop exits and `main()` calls `freeRequestList(requestHead)` (`src/memory.cpp`) to `delete` every linked list node and reset `requestHead` to `nullptr` before returning `0`.

The `requests[]` array is the primary record store for table views, ID lookups, and city statistics, while `requestHead` is a synchronized singly linked list used for request history. On `addRequest`, the new `ServiceRequest` is placed at `requests[count]` (`count++`) and `appendRequestNode(requestHead, newRequest)` adds a matching `RequestNode` at the tail of the list. On `updateRequest`, `requests[index]` is updated in place and `updateRequestNode(requestHead, id, requests[index])` walks the list to overwrite the node with the matching `id`. On `deleteRequest`, `deleteRequestAt` shifts subsequent array elements left (`count--`) and `deleteRequestNodeById(requestHead, id)` unlinks and `delete`s the node with that `id`.

## Data Structures in Memory

| Structure | Declared in | Size | Used by |
|---|---|---|---|
| `Road roads[MAX_RECORDS]` | `main()` (`src/main.cpp`) | 50 `Road` structs | `common.cpp`, `roads.cpp`, `sorting.cpp`, `search.cpp`, `statistics.cpp`, `memory.cpp` |
| `Facility facilities[MAX_RECORDS]` | `main()` (`src/main.cpp`) | 50 `Facility` structs | `common.cpp`, `facilities.cpp`, `statistics.cpp` |
| `EmergencyUnit units[MAX_RECORDS]` | `main()` (`src/main.cpp`) | 50 `EmergencyUnit` structs | `common.cpp`, `emergency.cpp`, `statistics.cpp` |
| `Utility utilities[MAX_RECORDS]` | `main()` (`src/main.cpp`) | 50 `Utility` structs | `common.cpp`, `utilities.cpp`, `statistics.cpp` |
| `ServiceRequest requests[MAX_RECORDS]` | `main()` (`src/main.cpp`) | 50 `ServiceRequest` structs | `common.cpp`, `requests.cpp`, `statistics.cpp` |
| `RequestNode* requestHead` (singly linked list) | `main()` (`src/main.cpp`) | Dynamic (1 heap node per request) | `common.cpp` (`seedSampleData`), `requests.cpp`, `memory.cpp` |
| `int connectivityMatrix[MATRIX_SIZE][MATRIX_SIZE]` | `main()` (`src/main.cpp`) | 4 x 4 `int` array (16 ints) | `common.cpp` (`seedSampleData`), `statistics.cpp`, `matrix.cpp` |
| `int* trafficData` (`new int[roadCount]`) | `analyzeTrafficDynamic()` (`src/memory.cpp`) | `roadCount` ints (lives only during the call, freed with `delete[]`) | `memory.cpp` (called by `showStatisticsReport` in `statistics.cpp`) |

## File Map

| File | Role | Main functions |
|---|---|---|
| `include/common.h` | Shared constants (`MAX_RECORDS`, `MATRIX_SIZE`), structs, and input/seed declarations | Declarations for `common.cpp` and `Road`, `Facility`, `EmergencyUnit`, `Utility`, `ServiceRequest`, `RequestNode` |
| `include/roads.h` | Module 1 header (Road CRUD and pointer display) | Declarations for `roads.cpp` |
| `include/facilities.h` | Module 2 header (Public Facility CRUD) | Declarations for `facilities.cpp` |
| `include/emergency.h` | Module 3 header (Emergency Unit CRUD) | Declarations for `emergency.cpp` |
| `include/utilities.h` | Module 4 header (Utility CRUD) | Declarations for `utilities.cpp` |
| `include/requests.h` | Module 5 header (Citizen Service Request CRUD) | Declarations for `requests.cpp` |
| `include/algorithms.h` | Search and Sort Center header | Declarations for `search.cpp` and `sorting.cpp` |
| `include/matrix.h` | 4x4 Zone Connectivity Matrix header | Declarations for `matrix.cpp` |
| `include/statistics.h` | City Statistics header | Declarations for `statistics.cpp` |
| `include/memory.h` | Pointers, dynamic memory, and linked list header | Declarations for `memory.cpp` |
| `src/main.cpp` | Program entry point, data ownership, main menu loop, cleanup | `displayMainMenu`, `main` |
| `src/common.cpp` | Input validation, string/table helpers, startup sample data | `inputEnded`, `trimText`, `readLine`, `isWholeNumber`, `readInt`, `readPositiveInt`, `readIntInRange`, `readText`, `selectOption`, `toLowerStr`, `fitText`, `seedSampleData` |
| `src/roads.cpp` | Module 1 CRUD on `roads[]` and pointer-based road display | `findRoadById`, `readUniqueRoadId`, `deleteRoadAt`, `printRoadByPointer`, `addRoad`, `viewRoads`, `updateRoad`, `deleteRoad`, `searchRoad`, `roadManagement` |
| `src/facilities.cpp` | Module 2 CRUD on `facilities[]` | `findFacilityById`, `readUniqueFacilityId`, `deleteFacilityAt`, `printFacilityRecord`, `addFacility`, `viewFacilities`, `updateFacility`, `deleteFacility`, `searchFacility`, `facilityManagement` |
| `src/emergency.cpp` | Module 3 CRUD on `units[]` | `findUnitById`, `readUniqueUnitId`, `deleteUnitAt`, `printUnitRecord`, `addUnit`, `viewUnits`, `updateUnit`, `deleteUnit`, `searchUnit`, `emergencyManagement` |
| `src/utilities.cpp` | Module 4 CRUD on `utilities[]` | `findUtilityById`, `readUniqueUtilityId`, `deleteUtilityAt`, `printUtilityRecord`, `addUtility`, `viewUtilities`, `updateUtility`, `deleteUtility`, `searchUtility`, `utilityMonitoring` |
| `src/requests.cpp` | Module 5 CRUD on `requests[]` synced with `requestHead` | `priorityToText`, `findRequestById`, `readUniqueRequestId`, `deleteRequestAt`, `addRequest`, `viewRequests`, `updateRequest`, `deleteRequest`, `searchRequest`, `citizenServiceRequests` |
| `src/search.cpp` | Linear and binary search algorithms on `roads[]` | `linearSearchRoadById`, `linearSearchRoadByName`, `binarySearchRoadById`, `isSortedById` |
| `src/sorting.cpp` | Bubble, selection, and insertion sorts plus Search & Sort Center menu | `swapRoads`, `bubbleSortById`, `selectionSortByName`, `conditionRank`, `insertionSortByCondition`, `runLinearSearchMenu`, `runBinarySearchMenu`, `searchAndSortCenter` |
| `src/matrix.cpp` | 4x4 zone connectivity matrix operations and sub-menu | `displayMatrix`, `updateMatrixConnection`, `checkZoneConnections`, `findMostConnectedZone`, `showTwoStepRoutes`, `matrixFeature` |
| `src/statistics.cpp` | City-wide summary report and statistics sub-menu | `showStatisticsReport`, `cityStatistics` |
| `src/memory.cpp` | Linked list operations, dynamic traffic array, pointer demo, system info | `appendRequestNode`, `updateRequestNode`, `deleteRequestNodeById`, `displayRequestList`, `freeRequestList`, `analyzeTrafficDynamic`, `runPointerDemo`, `systemInformation` |

## Menu Map

### Main Menu (`src/main.cpp`)

```text
=========================================
    SMART CITY INFRASTRUCTURE SYSTEM
=========================================
[1] Road & Transportation Management
[2] Public Facility Management
[3] Emergency Service Management
[4] Utility Monitoring
[5] Citizen Service Requests
[6] City Statistics
[7] Search and Sort Records
[8] System Information
[0] Exit
Enter your choice:
```

### [1] Road & Transportation Management (`src/roads.cpp`)

```text
===== ROAD & TRANSPORTATION MANAGEMENT =====
[1] Add Road
[2] View All Roads
[3] Update Road
[4] Delete Road
[5] Search Road by ID
[0] Back
Enter your choice:
```

### [2] Public Facility Management (`src/facilities.cpp`)

```text
===== PUBLIC FACILITY MANAGEMENT =====
[1] Add Facility
[2] View All Facilities
[3] Update Facility
[4] Delete Facility
[5] Search Facility by ID
[0] Back
Enter your choice:
```

### [3] Emergency Service Management (`src/emergency.cpp`)

```text
===== EMERGENCY SERVICE MANAGEMENT =====
[1] Add Emergency Unit
[2] View All Emergency Units
[3] Update Emergency Unit
[4] Delete Emergency Unit
[5] Search Emergency Unit by ID
[0] Back
Enter your choice:
```

### [4] Utility Monitoring (`src/utilities.cpp`)

```text
===== UTILITY MONITORING =====
[1] Add Utility
[2] View All Utilities
[3] Update Utility
[4] Delete Utility
[5] Search Utility by ID
[0] Back
Enter your choice:
```

### [5] Citizen Service Requests (`src/requests.cpp`)

```text
===== CITIZEN SERVICE REQUESTS =====
[1] Add Request
[2] View All Requests
[3] Update Request
[4] Delete Request
[5] Search Request by ID
[6] View Request History (Linked List)
[0] Back
Enter your choice:
```

### [6] City Statistics (`src/statistics.cpp`)

```text
===== CITY STATISTICS =====
[1] Statistics & Traffic Analysis
[2] City Connectivity Matrix
[0] Back
Enter your choice:
```

Sub-menu under `[2] City Connectivity Matrix` (`src/matrix.cpp`):

```text
===== CITY CONNECTIVITY MATRIX =====
[1] Display Connectivity Matrix
[2] Add / Update Connection
[3] Check Zone Connections
[4] Most Connected Zone
[5] Show Two-Step Routes
[0] Back
Enter your choice:
```

### [7] Search and Sort Records (`src/sorting.cpp`)

```text
===== SEARCH & SORT CENTER =====
[1] Linear Search
[2] Binary Search
[3] Sort by ID (Bubble Sort)
[4] Sort by Name (Selection Sort)
[5] Sort by Condition (Insertion Sort)
[0] Back
Enter your choice:
```

Sub-prompt under `[1] Linear Search` (`src/sorting.cpp`):

```text
[1] Search by ID
[2] Search by Name
Enter your choice:
```

### [8] System Information (`src/memory.cpp`)

Prints the `===== SYSTEM INFORMATION =====` summary and runs `runPointerDemo()` with no sub-menu choices, then returns to the main menu.

## Build

From the project root in PowerShell:

```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/common.cpp src/roads.cpp src/facilities.cpp src/emergency.cpp src/utilities.cpp src/requests.cpp src/search.cpp src/sorting.cpp src/matrix.cpp src/statistics.cpp src/memory.cpp -o smart_city.exe
```

Files are listed explicitly because `src/*.cpp` does not expand in every Windows shell. Run the compiled program with `.\smart_city.exe`.
