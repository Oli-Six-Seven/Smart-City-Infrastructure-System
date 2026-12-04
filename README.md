# Smart City Infrastructure System

A C++ console program that helps a city office keep track of roads, public facilities, emergency units, utilities and citizen service requests. It was built for the Data Structures final project (Milestone 3).

The program shows the data structures and algorithms from the course: arrays of structs, pointers, a dynamic array, a singly linked list, a 4x4 matrix, linear and binary search, and three hand-written sorts.

![Main menu](screenshots/01_main_menu.png)

## Contents

- [Download](#download)
- [Tech stack](#tech-stack)
- [Members and roles](#members-and-roles)
- [Features](#features)
- [Data structures and where they live](#data-structures-and-where-they-live)
- [Algorithms and Big-O](#algorithms-and-big-o)
- [Build from source](#build-from-source)
- [How to use](#how-to-use)
- [Running the tests](#running-the-tests)
- [Screenshots](#screenshots)
- [Folder map](#folder-map)
- [Documents](#documents)
- [Limits](#limits)
- [References](#references)

## Download

The ready-to-run program is on the [Releases page](../../releases/latest).

1. Download `smart_city.exe` from the latest release.
2. Double-click it, or run it from PowerShell with `.\smart_city.exe`.

The `.exe` is built with static linking, so it runs on Windows 10 or 11 without installing a compiler. Windows SmartScreen may warn that the file is from an unknown publisher; choose **More info**, then **Run anyway**.

The release also has the three PDF documents and the full source code (`.zip` and `.tar.gz`).

## Tech stack

| Part | What we used |
|---|---|
| Language | C++17 |
| Compiler | g++ 16.2.0 (WinLibs, MinGW-w64, UCRT runtime) |
| Standard library | `<iostream>`, `<string>`, `<iomanip>`, `<limits>` only. No `vector`, `map`, `sort` or other STL containers and algorithms: every structure and algorithm is written by hand. |
| Interface | Text menus in the Windows console |
| Storage | In memory only (arrays of structs, a linked list and a 2D array). Sample data loads at start. |
| Testing | 31 input scripts in `tests/`, piped into the program; results in the Test Report |
| Documents | Markdown, exported to PDF |
| Version control | Git and GitHub |
| Platform | Windows 10 or 11 |

## Members and roles

| Role | Member | Main files |
|---|---|---|
| Member 1: Project Leader / System Integration | Betita, Marry Jean M. | `main.cpp`, `common.h`, `common.cpp` |
| Member 2: Data Management Developer | Member 2 (name to follow) | `roads.cpp`, `facilities.cpp`, `emergency.cpp`, `utilities.cpp`, `requests.cpp` |
| Member 3: Algorithm Developer | Aboyme, Mylan Cristof P. | `search.cpp`, `sorting.cpp`, `algorithms.h` |
| Member 4: Memory & Pointer Developer | Member 4 (name to follow) | `memory.cpp`, the request linked list |
| Member 5: Matrix & Analytics Developer | Malabanan, Justine Lyle | `matrix.cpp`, `statistics.cpp` |
| Member 6: QA / Documentation / Technical Lead | Alvarez, Jerome Oliver | `tests/`, `docs/`, `screenshots/` |

Every member studied the whole program, since any member may be asked about any part during the defense.

## Features

- **Main dashboard** with options `[1]` to `[8]` and `[0]` Exit.
- **Five record modules** (Roads, Public Facilities, Emergency Units, Utilities, Citizen Requests). Each one can Add, View All, Update, Delete and Search by ID. Each module holds up to 50 records in an array of structs.
- **Request history** kept in a singly linked list (`RequestNode`), built with `new` and freed with `delete`.
- **City Statistics**: totals and counts made with loops, plus average and maximum traffic worked out in a dynamic array (`new int[n]`, then `delete[]`).
- **City Connectivity Matrix** (inside City Statistics): a 4x4 zone matrix with display, update, row check, most connected zone, and two-step routes (the matrix multiplied by itself).
- **Search and Sort Center** on roads: linear search (by ID or name), binary search (by ID), Bubble Sort (ID), Selection Sort (name) and Insertion Sort (condition).
- **System Information** with a pointer demo: value, address, pointer, dereference, and changing a value through a pointer.
- **Input checks** everywhere: letters, mixed input like `1abc`, blank text, numbers out of range, duplicate IDs, a full list, an empty list and unknown IDs all show a clear message.
- **Sample data** loads at start, so the demo works without typing records first. Data is not saved; it resets on every run.

## Data structures and where they live

| Structure | Used for | File |
|---|---|---|
| Arrays of structs (`Road`, `Facility`, `EmergencyUnit`, `Utility`, `ServiceRequest`), size `MAX_RECORDS = 50` | Records of each module | `include/common.h`, one `.cpp` per module |
| Singly linked list (`RequestNode`) | Request history, in the order requests were added | `src/memory.cpp`, `src/requests.cpp` |
| Dynamic array (`new int[n]` / `delete[]`) | Traffic levels for average and maximum | `src/memory.cpp` (`analyzeTrafficDynamic`) |
| Pointers and pointer arithmetic | Printing a record through a pointer, the pointer demo, `*(trafficData + i)` | `src/roads.cpp`, `src/memory.cpp` |
| 2D array, 4x4 (`connectivityMatrix`) | Road links between zones Z1 to Z4 | `src/matrix.cpp` |

## Algorithms and Big-O

`n` is the number of records in a module (at most 50). `m` is the number of zones (4).

| Operation | Function | Time |
|---|---|---|
| View, add, update, delete a record | `viewRoads`, `addRoad`, `updateRoad`, `deleteRoad` (and the same in each module) | `O(n)` |
| Linear search by ID or name | `linearSearchRoadById`, `linearSearchRoadByName` | `O(n)` |
| Binary search by ID (on a sorted copy) | `binarySearchRoadById` | `O(log n)` |
| Bubble Sort by ID (stops early when no swap) | `bubbleSortById` | `O(n^2)`, best `O(n)` |
| Selection Sort by name | `selectionSortByName` | `O(n^2)` |
| Insertion Sort by condition | `insertionSortByCondition` | `O(n^2)`, best `O(n)` |
| Traffic average and maximum | `analyzeTrafficDynamic` | `O(n)` |
| Linked list append, update, delete, free | `appendRequestNode`, `deleteRequestNodeById`, `freeRequestList` | `O(n)` |
| Matrix display, most connected zone | `displayMatrix`, `findMostConnectedZone` | `O(m^2)` |
| Two-step routes (matrix times itself) | `showTwoStepRoutes` | `O(m^3)` |

The full table, with space cost and reasons, is in section 7 of the [Technical Manual](docs/Technical_Manual.pdf).

## Build from source

You only need this if you want to compile the program yourself. To just run it, use the [Download](#download) section.

1. Install g++ with C++17 support. We used WinLibs (MinGW-w64, UCRT):

   ```powershell
   winget install BrechtSanders.WinLibs.POSIX.UCRT
   ```

   Open a new terminal, then check it with `g++ --version`. If the command is not found, add the WinLibs `mingw64\bin` folder to your `PATH` (Settings > System > About > Advanced system settings > Environment Variables > Path > New), then open a new terminal.

2. From the project folder, in PowerShell:

   ```powershell
   g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/common.cpp src/roads.cpp src/facilities.cpp src/emergency.cpp src/utilities.cpp src/requests.cpp src/search.cpp src/sorting.cpp src/matrix.cpp src/statistics.cpp src/memory.cpp -o smart_city.exe
   .\smart_city.exe
   ```

   The files are listed one by one on purpose, because `src/*.cpp` does not expand in every Windows shell. The build gives zero warnings.

3. To make a stand-alone `.exe` that runs on a PC without g++ (this is how the release file is built), add `-O2 -static` before `-o smart_city.exe`.

## How to use

Type the number of an option and press Enter. `[0]` goes back one menu, and `[0]` on the main menu exits.

| Main menu option | What it does |
|---|---|
| `[1]` Road & Transportation Management | Add, view, update, delete and search roads |
| `[2]` Public Facility Management | Same, for parks, schools, hospitals and other facilities |
| `[3]` Emergency Service Management | Same, for fire, police and medical units |
| `[4]` Utility Monitoring | Same, for power, water and other utilities |
| `[5]` Citizen Service Requests | Same, plus `[6]` View Request History (the linked list) |
| `[6]` City Statistics | `[1]` statistics and traffic analysis, `[2]` City Connectivity Matrix |
| `[7]` Search and Sort Records | Linear and binary search, three sorts on roads |
| `[8]` System Information | Project details and the pointer demo |
| `[0]` Exit | Frees the linked list and closes the program |

A short demo, using the sample data:

1. `[1]` then `[1]`: add road `105`, `Ortigas Ave`, `Zone 2`, traffic `4`, condition `2` (Fair). Then `[2]` to see it in the table.
2. `[7]` then `[2]`: binary search for road `102`.
3. `[6]` then `[2]` then `[5]`: see the two-step routes matrix.
4. Type `abc` at any menu: the program says the input is invalid and asks again.

## Running the tests

Each file in `tests/` is a list of inputs for one test case. Build the program, then feed a file to it:

```powershell
Get-Content tests\tc01_add_road.txt | .\smart_city.exe
```

See [tests/README.md](tests/README.md) for the full list and [docs/Test_Report.pdf](docs/Test_Report.pdf) for the results (39 cases, all PASS).

## Screenshots

| | |
|---|---|
| ![Road CRUD](screenshots/02_road_crud.png) | ![Linked list](screenshots/06_service_requests_linked_list.png) |
| Road records | Request history (linked list) |
| ![Statistics](screenshots/07_city_statistics.png) | ![Matrix](screenshots/09_connectivity_matrix.png) |
| City statistics | Connectivity matrix and two-step routes |
| ![Search and sort](screenshots/08_search_and_sort.png) | ![Input checks](screenshots/11_input_validation_errors.png) |
| Search and sort | Input checks |

All 11 screenshots are in [screenshots/](screenshots/).

## Folder map

```text
Smart-City-Infrastructure-System/
├── README.md
├── include/          headers: structs, constants and function declarations
├── src/              source code, one file per module
├── tests/            input scripts used for the Test Report
├── docs/             Technical Manual, System Architecture, Test Report (Markdown and PDF)
└── screenshots/      the program running
```

## Documents

- [Technical Manual](docs/Technical_Manual.pdf)
- [System Architecture](docs/System_Architecture.pdf)
- [Test Report](docs/Test_Report.pdf)

## Limits

- Data lives in memory only and resets on every run. There is no file or database storage.
- Each module holds at most 50 records.
- Search and sort work on roads only, which is enough to show each algorithm.
- The matrix has a fixed size of 4 zones.

## References

Course lecture slides (Data Structures):
1. Linear Architecture & Peer Code Audit
2. Multi-Dimensional Arrays & Matrices
3. Static Arrays & Traversal Operations (Sir Ebedo)
4. C++ Pointers & Memory Allocation
5. Singly, Doubly & Circular Linked Lists
6. Advanced Sorting Algorithms: Merge Sort and Quick Sort
7. Orientation & Introduction to ADTs
