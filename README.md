# Smart City Infrastructure System

A C++ console program that helps a city office keep track of roads, public facilities, emergency units, utilities and citizen service requests. It was built for the Data Structures final project (Milestone 3).

The program shows the data structures and algorithms from the course: arrays of structs, pointers, a dynamic array, a singly linked list, a 4x4 matrix, linear and binary search, and three hand-written sorts.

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
- **Input checks** everywhere: letters, mixed input like `1abc`, blank text, numbers out of range, duplicate IDs, a full list and unknown IDs all show a clear message.
- **Sample data** loads at start, so the demo works without typing records first. Data is not saved; it resets on every run.

## Requirements

- Windows 10 or 11
- g++ with C++17 support. We used WinLibs (MinGW-w64, UCRT):

```powershell
winget install BrechtSanders.WinLibs.POSIX.UCRT
```

Open a new terminal after installing, then check it with `g++ --version`.

## Build and run

From the project folder, in PowerShell:

```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/common.cpp src/roads.cpp src/facilities.cpp src/emergency.cpp src/utilities.cpp src/requests.cpp src/search.cpp src/sorting.cpp src/matrix.cpp src/statistics.cpp src/memory.cpp -o smart_city.exe
.\smart_city.exe
```

The files are listed one by one on purpose, because `src/*.cpp` does not expand in every Windows shell. The build gives zero warnings.

## Running the tests

Each file in `tests/` is a list of inputs for one test case. Feed it to the program:

```powershell
Get-Content tests\tc01_add_road.txt | .\smart_city.exe
```

See [tests/README.md](tests/README.md) for the full list and [docs/Test_Report.pdf](docs/Test_Report.pdf) for the results.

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

## References

Course lecture slides (Data Structures):
1. Linear Architecture & Peer Code Audit
2. Multi-Dimensional Arrays & Matrices
3. Static Arrays & Traversal Operations (Sir Ebedo)
4. C++ Pointers & Memory Allocation
5. Singly, Doubly & Circular Linked Lists
6. Advanced Sorting Algorithms: Merge Sort and Quick Sort
7. Orientation & Introduction to ADTs
