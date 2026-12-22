# SafeRoute – Unit-Wise C Programming Syllabus Mapping

This document maps every concept from Units I through V of the Engineering C Programming syllabus to its exact implementation in the SafeRoute source code.

---

## UNIT I: Problem Solving Approaches and C Basics

| Concept | Implementation in SafeRoute | File / Location |
| :--- | :--- | :--- |
| Problem statement & modelling | Campus emergency directory & reporting modelled with structs and menus | `saferoute.h`, `docs/project_overview.md` |
| Input/output requirements | Structured prompts, console tables, binary & text file outputs | `main.c`, `file_manager.c` |
| Algorithms & flowcharts | 10 core algorithms with numbered steps and Mermaid flowcharts | `docs/algorithms.md`, `docs/flowcharts.md` |
| Structure of a C program | Header guards, `#include`, `extern` globals, prototypes, `main()`, helper functions | `saferoute.h`, `main.c` |
| Preprocessor directives | `#ifndef SAFEROUTE_H`, `#define`, `#endif`, `#include` | `saferoute.h` |
| Keywords, identifiers, constants | `const char *APP_VERSION`, `#define` limits (`MAX_NAME_LEN`, `REPORT_ID_START`) | `saferoute.h`, `main.c` |
| Data types | `int`, `char`, `float`, `double`, `long`, `size_t`, `void` | All `.c` files |
| Operators | Arithmetic (`+`, `/`, `%`), relational (`<`, `>=`), logical (`&&`, `||`, `!`), ternary (`?:`), `sizeof` | `file_manager.c`, `reports.c`, `main.c` |
| Typecasting | `(double)resolvedOrClosed / (double)count`, `(float)resolvedTotal / (float)count`, `(unsigned char)ch` for `ctype.h` | `file_manager.c`, `reports.c`, `contacts.c` |
| Input/output functions | `printf()`, `fgets()`, `sscanf()`, `fscanf()`, `fprintf()`, `fputs()` | `main.c`, `file_manager.c` |
| Safe input validation | `readLineSafe()` handles newline stripping and buffer flushing; `readIntInRange()` validates integers via `strtol()` | `main.c` |

> **Safety Note on `scanf()` vs `fgets()`:** Raw `scanf("%s", ...)` is vulnerable to buffer overflows and newline traps. SafeRoute uses `fgets()` via `readLineSafe()` for console input, paired with `strtol()` / `sscanf()` / `fscanf()` for safe numeric parsing.

---

## UNIT II: Decision Control and Looping Statements

| Concept | Implementation in SafeRoute | File / Location |
| :--- | :--- | :--- |
| `if` statement | Null pointer checks, file open checks, duplicate ID checks | All `.c` files |
| `if-else` statement | Search found vs. not found messages, login success vs. failure | `contacts.c`, `reports.c`, `admin.c` |
| Nested `if` statements | Priority warning logic inside `handleEmergencyCategorySelection()` | `main.c` |
| `else-if` ladder | Mapping emergency menu choice (1–5) to category index; CLI flag parsing in `main()` | `main.c` |
| `switch` statement | Main menu (`main()`), sub-menus (`contactDirectoryMenu`, `locationDirectoryMenu`, `viewReportsMenu`, `adminDashboardMenu`), union input | `main.c`, `contacts.c`, `locations.c`, `reports.c`, `admin.c` |
| `while` loop | Reading file lines/records, login attempt loop, string case comparison | `admin.c`, `file_manager.c`, `main.c` |
| `do-while` loop | Main menu & sub-menu repetition, non-empty string input prompts | `main.c`, `contacts.c`, `locations.c`, `reports.c`, `admin.c` |
| `for` loop | Traversing contacts, locations, and reports arrays; building 2D matrix | `contacts.c`, `locations.c`, `reports.c`, `file_manager.c` |
| Nested loops | `containsIgnoreCase()` substring matching; `displayReportStatistics()` 2D matrix initialization & lookup | `main.c`, `reports.c` |
| `break` statement | Exiting `switch` cases and stopping early when a match is found | `main.c`, `reports.c`, `admin.c` |
| `continue` statement | Skipping non-matching records in `displayReportsByStatus()` and invalid input retries | `reports.c`, `main.c`, `admin.c` |
| `goto` statement | Single clearly documented input-validation retry (`goto retry_phone;`) in `promptValidatedPhone()` | `contacts.c` |

---

## UNIT III: Arrays and Strings

| Concept | Implementation in SafeRoute | File / Location |
| :--- | :--- | :--- |
| 1D arrays | Character input buffers (`char query[MAX_NAME_LEN]`), sample seed arrays (`samples[5]`) | `contacts.c`, `file_manager.c` |
| 2D arrays | `EMERGENCY_CATEGORIES[5][32]`, `CATEGORY_GUIDANCE[5][160]`, `REPORT_STATUSES[4][20]`, and `int matrix[5][4]` in analytics | `main.c`, `reports.c` |
| Array traversal & manipulation | Linear search, filtering, ID generation, statistics aggregation | `contacts.c`, `locations.c`, `reports.c` |
| String declaration & initialization | Fixed-width strings inside structs and global lookup tables | `saferoute.h`, `main.c` |
| `strcmp()` / `strncmp()` | Comparing CLI arguments, credentials, status values, `"SR"` prefix check | `main.c`, `file_manager.c`, `reports.c` |
| `strcpy()` | Copying categories, status values, `"SR"` prefix, sample records | `reports.c`, `contacts.c`, `file_manager.c` |
| `strcat()` | Constructing `"SR" + number` in `generateNextReportID()` | `reports.c` |
| `strlen()` | Validating empty inputs, phone length, roll number length, substring search | `main.c`, `contacts.c`, `reports.c` |
| Arrays of strings | `EMERGENCY_CATEGORIES`, `CATEGORY_GUIDANCE`, `REPORT_STATUSES` | `main.c` |

---

## UNIT IV: Functions and Pointers

| Concept | Implementation in SafeRoute | File / Location |
| :--- | :--- | :--- |
| Function declarations / prototypes | All module prototypes organized in shared header | `saferoute.h` |
| Function definitions & calls | Modular functions across 6 `.c` source files | All `.c` files |
| Functions without arguments/return | `displayWelcomeBanner(void)`, `displayMainMenu(void)`, `clearInputBuffer(void)` | `main.c` |
| Functions with arguments & return | `isValidPhoneNumber()`, `verifyAdminCredentials()`, `findContactIndexByID()` | `contacts.c`, `file_manager.c` |
| Recursive functions | `searchReportRecursive()` searches `Report` array recursively by ID | `reports.c` |
| Command-line arguments | `int main(int argc, char *argv[])` supporting `--help`, `-h`, `--admin`, `--summary` | `main.c` |
| Pointer declaration & initialization | `const struct Contact *ptr = contacts;` | `contacts.c` |
| Pointer arithmetic | `while (ptr < end) { displaySingleContact(ptr); ptr++; }` | `contacts.c` |
| Pass by value | Passing `count`, `index`, `contactID`, `recordIndex` | `contacts.c`, `reports.c`, `file_manager.c` |
| Pass by reference | `updateReportStatusByPointer(struct Report *targetReport, ...)`, `&sys` | `reports.c`, `main.c` |
| Pointer to pointer (`**`) | `appendContactRecord(struct Contact **list, ...)`, `loadContactsFromFile()`, `appendReportRecord()` | `contacts.c`, `locations.c`, `reports.c`, `file_manager.c` |
| `malloc()` | Initial allocation in `loadContactsFromFile()` and `appendContactRecord()` | `file_manager.c`, `contacts.c` |
| `calloc()` | Zero-initialized allocation in `loadLocationsFromFile()` and `loadReportsFromFile()` | `file_manager.c`, `locations.c`, `reports.c` |
| `realloc()` | Dynamic array growth when `count >= capacity` in `append*Record()` | `contacts.c`, `locations.c`, `reports.c` |
| `free()` | Releasing all allocated arrays on exit in `freeSystemMemory()` | `file_manager.c`, `main.c` |

---

## UNIT V: User-Defined Data Types and File Management

| Concept | Implementation in SafeRoute | File / Location |
| :--- | :--- | :--- |
| Structures | `struct Contact`, `struct Reporter`, `struct Report`, `struct Location`, `struct AdminAccount`, `struct SafeRouteSystem` | `saferoute.h` |
| Structure initialization | Sample arrays `samples[5]` initialized with brace initializers | `file_manager.c` |
| Accessing members (`.` and `->`) | `sys.contactCount`, `c->contactID`, `r->reporter.name` | `main.c`, `contacts.c`, `reports.c` |
| Nested structures | `struct Reporter reporter;` inside `struct Report` | `saferoute.h`, `reports.c` |
| Pointers to structures | `struct SafeRouteSystem *sys`, `struct Report *targetReport`, `struct Contact *target` | All `.c` files |
| Unions | `union EmergencyDetail` inside `struct Report` storing category-specific fields | `saferoute.h`, `reports.c` |
| Storage classes (`static`, `extern`) | `extern` globals (`APP_VERSION`, `totalSessionOperations`, category arrays); `static` session counter & file-local helpers | `saferoute.h`, `main.c`, `reports.c`, `file_manager.c` |
| File modes (`r`, `w`, `a`, `rb`, `wb`, `ab`, `r+b`) | Binary read/write/append/random-update + text read/write/append | `file_manager.c` |
| `fopen()`, `fclose()` | Safe file open/close with `NULL` checks on every file operation | `file_manager.c` |
| `fread()`, `fwrite()` | Reading/writing struct records in `.dat` files | `file_manager.c` |
| `fprintf()`, `fscanf()`, `sscanf()` | Exporting & parsing `data/report_summary.txt` and `data/activity_log.txt` | `file_manager.c` |
| `fgets()`, `fputs()` | Reading/writing text headers and lines in `report_summary.txt` & `activity_log.txt` | `file_manager.c` |
| `fseek()`, `ftell()`, `rewind()` | Computing binary file size & record count; in-place `"r+b"` record update | `file_manager.c` |
| `remove()`, `rename()` | Safe temporary-file replacement in `saveReportsToFile()` | `file_manager.c` |

---

## Concepts Summary: Integrated vs. Isolated
All required syllabus concepts from Units I–V are **directly integrated into the live SafeRoute application** (zero isolated/dead demo functions). Even `goto` (Unit II) and `searchReportRecursive()` (Unit IV) are actively executed during phone validation and report ID lookup.
