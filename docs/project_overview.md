# SafeRoute – Project Overview

## 1. Project Title
**SafeRoute – Campus Emergency Assistance and Reporting System**

## 2. Abstract
SafeRoute is a console-based C application designed as an offline academic simulation to centralize campus emergency contact details, assistance locations, emergency category guidance, and incident reporting. First-year students often face confusion during campus incidents regarding whom to contact or where to seek help. SafeRoute solves this problem using a structured menu-driven interface backed by local binary (`.dat`) and text (`.txt`) files, demonstrating all five units of the first-year Engineering C Programming syllabus.

> **Important Disclaimer:** SafeRoute is an offline software simulation for academic demonstration only. It does not send real alerts, contact authorities automatically, provide GPS tracking, or replace actual emergency services.

## 3. Introduction
Campus safety relies on quick access to accurate contacts and physical assistance points such as medical rooms, security desks, and maintenance offices. In a large campus, new students may not remember building names, floor numbers, or extension numbers. SafeRoute organizes this information into six modular components built strictly with standard C libraries (`stdio.h`, `stdlib.h`, `string.h`, `math.h`, `time.h`, `ctype.h`) and GCC-compatible ANSI C code.

## 4. Problem Statement
Students—especially first-year undergraduates—frequently do not know:
- Which campus authority to contact for a specific emergency (Medical, Fire, Security, Electrical, or General Assistance).
- Where campus assistance desks are physically located and how to reach them.
- How to formally log an incident and check whether their report is Pending, In Progress, Resolved, or Closed.

## 5. Existing System vs. Proposed System
| Aspect | Existing Manual System | Proposed SafeRoute System |
| :--- | :--- | :--- |
| Contact Lookup | Scattered notice boards or word-of-mouth | Centralized searchable directory (by name & category) |
| Campus Directions | Verbal directions | Stored building, floor, phone, and text directions |
| Incident Reporting | Paper registers with no tracking ID | Auto-generated persistent ID (`SR1001`, `SR1002`, ...) |
| Report Tracking | Manual follow-up required | Search by ID (recursive search), category, or status |
| Data Persistence | Easily misplaced paper records | Local binary `.dat` files and exported `.txt` summary |

## 6. Objectives
1. Provide a centralized, offline directory of campus emergency contacts and assistance locations.
2. Guide users to the right contact and location based on emergency category selection.
3. Enable students to register emergency reports with unique persistent IDs.
4. Provide administrators with tools to manage contacts, locations, and report statuses.
5. Demonstrate all core C programming concepts across Units I–V in a clean, beginner-friendly architecture.

## 7. Scope
- **Included:** Console UI, 6 functional modules, local binary/text persistence, input validation, CLI startup options (`--help`, `--admin`, `--summary`), and offline academic admin login.
- **Excluded (Out of Scope):** Live SMS/email dispatch, internet/cloud databases, real-time GPS mapping, and production cryptographic authentication.

## 8. Hardware & Software Requirements
### Hardware Requirements
- Processor: Any x86/x64 processor (Intel/AMD)
- RAM: 256 MB minimum (512 MB+ recommended)
- Disk Space: 10 MB free space for source code, executable, and `data/` files
- Display/Input: Standard keyboard and console window

### Software Requirements
- Operating System: Windows (10/11 or compatible)
- Compiler: GCC (tested with MinGW GCC 3.4.2 in Dev-C++, compatible with modern GCC / VS Code)
- Language Standard: ANSI C (C89/C90 compatible)
- Standard Libraries: `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<math.h>`, `<time.h>`, `<ctype.h>`

## 9. System Architecture & Module Descriptions
```
+-------------------------------------------------------------+
|                   main.c (Entry & Menu)                     |
|   CLI Args | Main Menu | Module 2 (Category) | Safe Input   |
+------+---------------+---------------+---------------+------+
       |               |               |               |
       v               v               v               v
+------------+  +------------+  +------------+  +-------------+
| contacts.c |  |locations.c |  | reports.c  |  |   admin.c   |
| (Module 1) |  | (Module 3) |  |(Modules 4,5|  |  (Module 6) |
+------+-----+  +------+-----+  +------+-----+  +------+------+
       |               |               |               |
       +---------------+-------+-------+---------------+
                               |
                               v
                  +-------------------------+
                  |     file_manager.c      |
                  |  Binary (.dat) & Text   |
                  |   (.txt) Persistence    |
                  +-------------------------+
```

- **Module 1 (`contacts.c`) – Emergency Contact Directory:** View all contacts (using pointer arithmetic), search by name or category, add/update contacts with duplicate ID checks and phone validation.
- **Module 2 (`main.c`) – Emergency Category Selection:** Choose Medical, Fire, Security, Electrical, or Other Emergency to view guidance, matching contacts, suggested locations, and a real-emergency warning.
- **Module 3 (`locations.c`) – Campus Assistance Directory:** View and search campus help desks with building, floor, contact number, and configurable text directions.
- **Module 4 (`reports.c`) – Emergency Report Registration:** Collect student details (`Reporter`), incident details, and category-specific fields (`union EmergencyDetail`), validate inputs, assign `Pending`, and generate unique persistent `SR10xx` IDs.
- **Module 5 (`reports.c`) – Report Management:** Display all reports, recursive ID search, filter by category/Pending/Resolved, 2D analytics matrix, and pointer-based status updates.
- **Module 6 (`admin.c`) – Administrator Panel:** Login against `data/admin.dat` (academic demo only), manage contacts/locations, update report statuses, export/view `data/report_summary.txt`, and view `data/activity_log.txt`.

## 10. Data Structure Descriptions
- `struct Contact`: Stores `contactID`, `name`, `designation`, `category`, `phoneNumber`.
- `struct Reporter`: Stores `name`, `rollNumber`, `department` (nested inside `struct Report`).
- `union EmergencyDetail`: Stores category-specific metadata (`medical`, `fire`, `security`, `electrical`, `general`) sharing memory.
- `struct Report`: Stores `reportID`, nested `struct Reporter`, `emergencyCategory`, `incidentLocation`, `incidentDescription`, `reportStatus`, `registrationDate`, and `union EmergencyDetail`.
- `struct Location`: Stores `locationID`, `locationName`, `buildingName`, `floor`, `category`, `directions`, `contactNumber`.
- `struct AdminAccount`: Stores sample demonstration `username` and `password`.
- `struct SafeRouteSystem`: Holds dynamic arrays (`contacts`, `locations`, `reports`) and their `count`/`capacity` fields.

## 11. Limitations & Future Enhancements
### Limitations
- Single-user local console interface without network synchronization.
- Sample admin credentials use plain-text storage strictly for offline academic demonstration.
- Fictional sample contacts and locations must be updated before any campus display.

### Future Enhancements
- Password hashing (e.g., SHA-256 with salt) for administrator accounts.
- CSV/JSON export options for administrative reporting.
- Multi-campus building wing filtering and automated backup rotation.

## 12. Conclusion
SafeRoute successfully fulfills all functional requirements of a beginner-friendly campus emergency assistance and reporting simulator while meaningfully demonstrating every required C concept from Units I through V.

## 13. References
1. Kernighan, B. W., & Ritchie, D. M., *The C Programming Language* (2nd Edition).
2. Let Us C – Yashavant Kanetkar.
3. Engineering C Programming Syllabus (Units I–V).
