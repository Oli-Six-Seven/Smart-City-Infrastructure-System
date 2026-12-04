# Test input scripts

Each `.txt` file holds the keyboard input for one test case, one answer per line. The program starts with the sample data loaded, so every test begins from the same records.

## How to run one test

Build the program first (see the main README), then in PowerShell:

```powershell
Get-Content tests\tc01_add_road.txt | .\smart_city.exe
```

In Git Bash:

```bash
./smart_city.exe < tests/tc01_add_road.txt
```

When the file runs out of lines, the program prints `[Input ended. Closing the program safely.]` and exits. Most scripts end with `0` lines so the program exits through the menus instead.

## Test list

| File | What it checks |
|---|---|
| `tc01_add_road.txt` | Add road 105 and view it in the list |
| `tc02_view_roads.txt` | View all sample roads in a table |
| `tc03_duplicate_id.txt` | Adding a road with an ID that already exists is refused |
| `tc04_update_road.txt` | Update every field of road 101 |
| `tc05_delete_road.txt` | Delete road 101; later records shift left |
| `tc06_search_road.txt` | Search road 104 by ID |
| `tc07_not_found.txt` | Search for an ID that does not exist |
| `tc08_add_facility.txt` | Add a public facility |
| `tc09_add_unit.txt` | Add an emergency unit |
| `tc10_update_utility.txt` | Update a utility's status and usage |
| `tc11_add_request.txt` | Add a request; it appears in the array and the linked list |
| `tc12_update_request.txt` | Update a request; the linked list node changes too |
| `tc13_delete_first_request.txt` | Delete the head node of the linked list |
| `tc14_delete_last_request.txt` | Delete the last node of the linked list |
| `tc15_delete_only_record.txt` | Delete roads until the list is empty |
| `tc16_statistics.txt` | City statistics report with the dynamic traffic array |
| `tc17_statistics_empty.txt` | Statistics after all roads are deleted |
| `tc18_linear_search.txt` | Linear search by ID and by name (upper or lower case), plus a name that does not exist |
| `tc19_binary_search.txt` | Binary search by ID on the sorted copy |
| `tc20_bubble_sort.txt` | Bubble Sort by ID |
| `tc21_selection_sort.txt` | Selection Sort by name |
| `tc22_insertion_sort.txt` | Insertion Sort by condition (Good, Fair, Poor) |
| `tc23_matrix.txt` | Show and update the zone connectivity matrix |
| `tc24_two_step_routes.txt` | Two-step routes (matrix times matrix) |
| `tc25_matrix_self_link.txt` | A zone cannot be linked to itself |
| `tc26_system_info.txt` | System information and the pointer demo |
| `tc27_invalid_input.txt` | Letters, `1abc`, blank text and out-of-range numbers |
| `tc28_full_array.txt` | Fill the road list to 50 records, then try one more |
| `tc29_eof_mid_menu.txt` | Input ends inside a sub-menu; the program closes safely |
| `tc30_zero_negative_id.txt` | IDs of 0 and below are refused |
| `tc31_empty_requests.txt` | Update and Delete on an empty request list are refused |

The expected and actual results for each case are in [../docs/Test_Report.pdf](../docs/Test_Report.pdf).
