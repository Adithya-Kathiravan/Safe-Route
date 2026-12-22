# SafeRoute – Campus Emergency Assistance and Reporting System

> **Offline Academic Simulation Notice:** SafeRoute is a first-year B.Tech (AI & DS) C programming mini project. It is an offline console simulation and **does not** dispatch real emergency services, send live alerts, or provide GPS tracking. All sample contacts, locations, reports, and administrator credentials are fictional demonstration data.

## Problem Statement
During campus emergencies, first-year students often do not know whom to contact, which campus office handles a specific emergency type, or how to reach assistance desks quickly. Paper-based incident registers also make it difficult to track whether a reported issue has been resolved.

**SafeRoute** provides a centralized, offline, menu-driven C console application for searching emergency contacts, viewing campus assistance directions, receiving category-specific emergency guidance, and registering/tracking incident reports with persistent local storage.

---

## Features
1. **Emergency Contact Directory (`contacts.c`)**
   - View all contacts, search by name (case-insensitive), or filter by category (`Medical`, `Fire`, `Security`, `Electrical`, `General Assistance`).
   - Duplicate contact ID prevention and validated phone number entry.
2. **Emergency Category Selection (`main.c`)**
   - Choose an emergency type (`Medical`, `Fire`, `Security`, `Electrical`, `Other`) to immediately see safety instructions, matching campus contacts, suggested assistance locations, and real-emergency warnings.
3. **Campus Assistance Directory (`locations.c`)**
   - Search campus assistance desks by name/building or category with floor details, phone extensions, and configurable text directions.
4. **Emergency Report Registration (`reports.c`)**
   - Register incidents with validated student details (`Reporter`), category-specific attributes (`union EmergencyDetail`), automatic `Pending` status, and persistent unique IDs (`SR1001`, `SR1002`, ...).
5. **Report Management & Analytics (`reports.c`)**
   - View all reports, search by ID (recursive search), filter by category or status (`Pending`, `In Progress`, `Resolved`, `Closed`), and view a 2D Category-vs-Status analytics matrix.
6. **Administrator Panel (`admin.c`) & File Persistence (`file_manager.c`)**
   - Authenticated offline admin login (`data/admin.dat`), add/update contacts and locations, update report statuses in-place (`r+b` mode), export text summaries (`data/report_summary.txt`), and view system activity logs.

---

## Technologies Used
- **Language:** C (ANSI C / C89-compatible for Dev-C++, VS Code, and modern GCC)
- **Compiler:** GCC (tested with MinGW GCC 3.4.2)
- **OS Target:** Windows Console
- **Standard C Libraries Only:** `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<math.h>`, `<time.h>`, `<ctype.h>`
- **Storage:** Local binary (`.dat`) and text (`.txt`) files

---

## C Syllabus Concepts Demonstrated
- **Unit I:** Preprocessor directives, constants, data types, operators, explicit typecasting, safe `fgets()` + `strtol()` input validation.
- **Unit II:** `if`, `if-else`, nested `if`, `else-if` ladder, `switch`, `while`, `do-while`, `for`, nested loops, `break`, `continue`, and a single documented `goto` phone-validation demo.
- **Unit III:** 1D & 2D arrays (`EMERGENCY_CATEGORIES`, `CATEGORY_GUIDANCE`, `REPORT_STATUSES`, analytics `matrix[5][4]`), `strcmp()`, `strcpy()`, `strcat()`, `strlen()`.
- **Unit IV:** Modular functions across 6 `.c` files, recursive report search (`searchReportRecursive`), CLI arguments (`--help`, `--admin`, `--summary`), pointer arithmetic, pass-by-reference, pointer-to-pointer (`**`), and dynamic memory (`malloc`, `calloc`, `realloc`, `free`).
- **Unit V:** `struct` (`Contact`, `Reporter`, `Report`, `Location`, `AdminAccount`), nested structures, tagged `union` (`EmergencyDetail`), `static` & `extern` storage classes, binary & text file modes (`r`, `w`, `a`, `rb`, `wb`, `ab`, `r+b`), `fseek`, `ftell`, `rewind`, `remove`, `rename`.

---

## Folder Structure
```text
SafeRoute/
├── main.c                  # Entry point, CLI flags, Main Menu, Module 2, safe input helpers
├── saferoute.h             # Shared constants, structs, union, externs, prototypes
├── contacts.c              # Module 1: Emergency Contact Directory
├── locations.c             # Module 3: Campus Assistance Locations
├── reports.c               # Modules 4 & 5: Report Registration, Search, Analytics & Updates
├── admin.c                 # Module 6: Administrator Panel
├── file_manager.c          # Binary (.dat) & text (.txt) persistence and memory cleanup
├── data/
│   ├── contacts.dat        # Sample emergency contacts (binary)
│   ├── locations.dat       # Sample campus locations (binary)
│   ├── reports.dat         # Sample & user-registered reports (binary)
│   ├── admin.dat           # Sample academic admin login (binary)
│   └── report_summary.txt  # Exported human-readable report summary
├── docs/
│   ├── project_overview.md
│   ├── syllabus_mapping.md
│   ├── algorithms.md
│   ├── flowcharts.md
│   ├── test_cases.md
│   └── team_responsibilities.md
├── README.md
└── .gitignore
```

---

## Compilation and Execution Instructions

### Compile with GCC (Windows / Dev-C++ / MinGW)
Open a terminal inside the `SafeRoute` folder and run:
```bash
gcc -Wall -Wextra -ansi -pedantic main.c contacts.c locations.c reports.c admin.c file_manager.c -o saferoute.exe -lm
```
*(If using Dev-C++'s bundled GCC directly without PATH configured:)*
```powershell
& "C:\Users\Dinesh\Dev-Cpp\bin\gcc.exe" -Wall -Wextra -ansi -pedantic main.c contacts.c locations.c reports.c admin.c file_manager.c -o saferoute.exe -lm
```

### Run the Application
```bash
# Standard interactive menu
saferoute.exe

# Launch directly into Administrator Login
saferoute.exe --admin

# Print 2D report analytics & export data/report_summary.txt
saferoute.exe --summary

# Show CLI help
saferoute.exe --help
```

> **Sample Academic Admin Credentials (Offline Demo Only):**  
> Username: `admin` | Password: `safe2026`  
> *(Change or remove before any non-classroom deployment; plain-text storage is for academic demonstration only.)*

---

## Sample Console Output
```text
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

Enter your choice: 2

=============================================
    MODULE 2: EMERGENCY CATEGORY SELECTION
=============================================
  1. Medical Emergency
  2. Fire Emergency
  3. Security Emergency
  4. Electrical Emergency
  5. Other Emergency
  6. Return to Main Menu
Select emergency type (1-6): 1

=============================================
  ASSISTANCE GUIDE: Medical
=============================================
Immediate Guidance:
  Stay calm, do not move an injured person unnecessarily, and call campus medical staff.
Priority Warning: Life/safety critical category! Contact verified
real emergency services (ambulance/fire brigade) immediately.
```

---

## Team Contributions (4-Member B.Tech AI & DS Team)
| Member | Role | Owned Files |
| :--- | :--- | :--- |
| Member 1 | Main System, Navigation & Category Selection | `main.c`, `saferoute.h` |
| Member 2 | Contact & Campus Location Management | `contacts.c`, `locations.c` |
| Member 3 | Emergency Report Registration & Management | `reports.c` |
| Member 4 | File Persistence, Admin Panel, Testing & Docs | `file_manager.c`, `admin.c`, `docs/` |

See [docs/team_responsibilities.md](docs/team_responsibilities.md) for detailed function-level ownership.

---

## Future Enhancements
- Cryptographic password hashing for administrator accounts.
- CSV export for spreadsheet integration.
- Configurable multi-block campus maps and backup rotation.
