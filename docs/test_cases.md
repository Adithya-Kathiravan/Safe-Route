# SafeRoute – Test Cases and Execution Results

**Compiler Used:** `gcc.exe (GCC) 3.4.2 (mingw-special)`  
**Compile Command:** `gcc -Wall -Wextra -ansi -pedantic main.c contacts.c locations.c reports.c admin.c file_manager.c -o saferoute.exe -lm`  
**Build Result:** 0 errors, 0 warnings  
**Environment:** Windows Console (offline execution)

---

## Test Case Summary (24 / 24 Passed)

| ID | Test Scenario | Input / Action | Expected Output | Observed Result | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| TC-01 | Successful contact search by name & category | Menu `1` -> `2` -> `"Asha"`; then `3` -> `1` (Medical) | Displays `Dr. Asha Verma [SAMPLE]` with ID, designation, category, phone | Matched `Dr. Asha Verma [SAMPLE]` and `Found 1 matching contact(s)` | **PASS** |
| TC-02 | Unsuccessful contact search | Menu `1` -> `2` -> `"NonExistentPersonXYZ"` | Prints `No contacts matched "NonExistentPersonXYZ".` | Printed exact message without crash | **PASS** |
| TC-03 | Valid incident registration | Menu `4` -> `Rohan Kulkarni`, `AI26099`, `B.Tech AI & DS`, Category `1`, location, description, union details | Generates `SR1003`, assigns `Pending`, appends to `reports.dat` | Printed `Your Report ID : SR1003`, `Initial Status : Pending` | **PASS** |
| TC-04 | Invalid incident registration (bad roll number) | Enter `"BAD"` for Roll Number | Rejects input and re-prompts | Printed `Error: Roll number must be 4-20 alphanumeric chars with at least 1 digit.` | **PASS** |
| TC-05 | Unique report ID generation across restarts | Register reports after seeded `SR1001`, `SR1002`; restart and register `SR1004`–`SR1010` | Sequential unique IDs `SR1003`..`SR1010` with zero duplicates | Generated `SR1003` then `SR1004` through `SR1010` | **PASS** |
| TC-06 | Report retrieval by ID, category & status | Menu `5` -> `2` -> `"SR1003"`; `3` -> `1`; `4` (Pending); `5` (Resolved); `6` (Matrix) | Recursive search finds `SR1003`; status filters & 2D matrix display accurately | Found `SR1003`, displayed Pending/Resolved filters & 2D matrix | **PASS** |
| TC-07 | Report status update (`r+b` random access) | Admin Menu `8` -> `"SR1003"` -> `2` (`In Progress`), then restart & query `SR1003` | Updates `SR1003` in `reports.dat` in-place; persists across restart | Printed `Success: Report SR1003 status updated to 'In Progress'` and persisted after restart | **PASS** |
| TC-08 | Administrator login success | Menu `6` -> `admin` / `safe2026` | Grants access to Administrator Panel | Printed `Login successful! Welcome, admin.` | **PASS** |
| TC-09 | Administrator login failure (3 attempts) | Menu `6` -> `admin` / `wrongpass` (x3) | Denies access after 3 failed attempts and returns to Main Menu | Printed `Too many failed login attempts. Returning to Main Menu.` | **PASS** |
| TC-10 | File persistence across restarts | Register `SR1003`, exit (`7`), relaunch `saferoute.exe`, view reports | `SR1003` loaded from `data/reports.dat` | `SR1003` (`Rohan Kulkarni`) loaded after restart | **PASS** |
| TC-11 | Missing file handling | Delete `data/` folder and start `saferoute.exe` | Safely recreates `data/` and seeds sample `.dat` files | Created `contacts.dat`, `locations.dat`, `reports.dat`, `admin.dat` | **PASS** |
| TC-12 | Duplicate record validation (Contact & Location IDs) | Admin Menu `2` -> `101`; Admin Menu `5` -> `201` | Rejects duplicate IDs `101` and `201` | Printed `Contact ID 101 already exists` and `Location ID 201 already exists` | **PASS** |
| TC-13 | Invalid menu input handling | Enter `"abc"`, then `99` at Main Menu (`1–7`) | Rejects non-numeric and out-of-range inputs cleanly | Printed `Error: Invalid number` and `Choice must be between 1 and 7` | **PASS** |
| TC-14 | Empty string handling | Press Enter (`""`) at Student Name prompt | Rejects empty string and re-prompts | Printed `Error: Student name cannot be empty.` | **PASS** |
| TC-15 | Excessively long input handling | Enter 300 `'X'` characters for Incident Location & Description | Truncates safely to buffer limit and flushes extra stdin | Truncated safely without spilling into subsequent prompts | **PASS** |
| TC-16 | Multiple reports & categories | Register 7 additional reports across all 5 categories (`SR1004`–`SR1010`) | All 10 reports saved, counted, and summarized | `--summary` confirmed `Total Reports: 10` | **PASS** |
| TC-17 | Multiple contacts & phone validation (`goto`) | Admin Menu `2` -> ID `106`, enter `"badphone"`, then `"000-101-1066"`, then update phone to `"000-101-9999"` | Rejects `"badphone"`, accepts valid phone, persists contact update | Printed `Invalid phone number`, `Contact ID 106 added`, `Contact ID 106 updated` | **PASS** |
| TC-18 | Campus assistance locations CRUD & search | Module `3` display/search (`"Medical"`, Category `3`), Admin add `206` & update `206` | Displays building/floor/directions; adds & updates location `206` | Displayed sample locations and printed `Location ID 206 added` / `updated` | **PASS** |
| TC-19 | Dynamic memory allocation (`malloc`, `calloc`, `realloc`, `free`) | Start with `INITIAL_CAPACITY = 8`, grow reports from 3 to 10 | `realloc()` doubles capacity to 16 without crash or data loss | Registered through `SR1010` cleanly; `--summary` reported all 10 | **PASS** |
| TC-20 | Binary file reading & writing (`rb`, `wb`, `ab`, `r+b`) | Startup load (`rb`), seed (`wb`), register (`ab`), update status (`r+b`) | Accurate record counts and intact structs on reload | Verified across multiple restarts | **PASS** |
| TC-21 | Text file export, append & scan (`w`, `r`, `a`) | Admin Menu `9` (Export), `10` (View Summary & Activity Log) | Writes `data/report_summary.txt`, appends `data/activity_log.txt`, verifies via `fscanf()` | Printed `Verified via file scan` and displayed summary & log | **PASS** |
| TC-22 | Corrupted binary file recovery | Append 5 trailing garbage bytes to `data/contacts.dat`, run `saferoute.exe --summary` | Warns about trailing bytes and loads valid complete records safely | Printed `may contain corrupted trailing bytes` and exited `0` | **PASS** |
| TC-23 | Module 2 Emergency Category Selection | Menu `2` -> `1` (Medical Emergency) | Prints guidance, life-safety warning, medical contact, and Medical Room directions | Displayed `ASSISTANCE GUIDE: Medical`, `Dr. Asha Verma`, `Medical Room` | **PASS** |
| TC-24 | Command-line arguments (`--help`, `--admin`, `--summary`) | Launch with `--help`, `--admin`, and `--summary` | `--help` prints usage; `--admin` opens login; `--summary` exports & prints stats | All 3 flags executed with exit code `0` | **PASS** |

---

## Sample Terminal Output (Actual Execution Capture)

```text
=============================================
      SAFEROUTE (v1.0.0)
  CAMPUS EMERGENCY ASSISTANCE SYSTEM
=============================================
---------------------------------------------
NOTICE: Offline academic simulation only.
In a real emergency, contact verified campus
or local emergency services directly!
---------------------------------------------

=============================================
             SAFEROUTE
 CAMPUS EMERGENCY ASSISTANCE SYSTEM
=============================================

1. Emergency Contact Directory
2. Emergency Category Selection
3. Campus Assistance Locations
4. Register Emergency Report
5. View Previous Reports
6. Administrator Login
7. Exit

Enter your choice:
```

### Sample `--summary` Output
```text
=============================================================
           REPORT ANALYTICS MATRIX (2D ARRAY SUMMARY)
=============================================================
Category             | Pending | In Progress | Resolved | Closed
-------------------------------------------------------------
Medical              | 1       | 1           | 0        | 0
Fire                 | 0       | 0           | 0        | 0
Security             | 0       | 0           | 0        | 0
Electrical           | 0       | 0           | 1        | 0
General Assistance   | 0       | 0           | 0        | 0
-------------------------------------------------------------
Total Reports: 3 | Resolved/Closed: 1 | Completion: 33.3% (Floor: 33%)
Summary exported to 'data/report_summary.txt'.
```
