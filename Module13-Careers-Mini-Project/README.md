# Assignment 11 – Module 13: Careers & Mini-Project

## Mini-project: Record Manager

This is my record manager from Modules 7–9, built into one complete application. It keeps a list of records (ID and name) and saves them to a file, so data is still there the next time the program runs. Admins can add, edit, delete, view, and search records. Regular users can only view and search. Both roles can use a search assistant that understands plain requests like `find Morgan`.

All the code is in `main.cpp`. A comment at the top of the file shows where each checklist item is.

## Course modules I used

| Course module | Where it shows up in this project |
| --- | --- |
| Module 2: Menus, Switch Case & Application Flow | Role menu, admin menu, and user menu use loops and `switch` statements |
| Module 5: Records, Headers & Functions | `Record` struct and helper functions such as `trim()`, `toLower()`, `readInteger()`, `readName()` |
| Module 6: Creating Classes & Objects | `RecordManager`, `SearchAssistant`, `User`, `Admin`, `RegularUser` classes |
| Module 7: Security, Roles & Binary Search | Admin and Regular User roles (inheritance and a virtual `showPermissions()`), binary search by ID on a sorted vector |
| Module 8: Input Validation & Protecting Data | Whole-number checks, menu ranges, positive IDs, name rules, duplicate-ID protection, delete confirmation |
| Module 9: Using AI to Expand Your Application | The search assistant I designed in Module 9, now connected to the real records |
| File access / long-term data storage | Records load from and save to `records.csv` |

## Mini-project checklist

| # | Requirement | How I met it |
| --- | --- | --- |
| 1 | Menu | Role menu → Admin menu (8 options) or Regular User menu (5 options) |
| 2 | Functions | Input helpers, string helpers, and class member functions keep `main()` short |
| 3 | Data storage | `records.csv` is loaded at startup and saved after every add, edit, or delete. On the first run the program creates the file with three sample records. Damaged lines are skipped with a warning instead of crashing the program |
| 4 | Input validation | Rejects letters, decimals, `12abc`, out-of-range menu choices, zero/negative IDs, blank names, names over 80 characters, and commas in names (a comma would break the CSV file) |
| 5 | Search | Binary search by ID, plus case-insensitive partial name search (`mor` finds `Morgan Diaz`) |
| 6 | User roles | `Admin` and `RegularUser` inherit from `User`. Only `Admin` has add, edit, and delete |
| 7 | Original feature | Search assistant: type a request like `find lee` or `show record 102`. It removes filler words and matches what's left against names and IDs. It is read-only and only shows real records |
| 8 | GitHub repository | This folder |

The search assistant is an offline mock. Simple keyword matching stands in for an AI model, so it needs no internet or API key. Role selection shows how permissions work; it is not a secure login.

## How to run

From this folder:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o record_manager
```

Windows: `./record_manager.exe`

macOS/Linux: `./record_manager`

The program creates `records.csv` in the folder you run it from.

## Example session

```text
Admin Menu
...
Choice: 4
Ask (e.g. find Morgan): find lee
[Assistant] Matching records:
ID: 103 | Name: Jordan Lee
ID: 104 | Name: Sam Lee

Choice: 5
New record ID: 101
A record with ID 101 already exists. Nothing was changed.

Choice: 3
Name or part of a name: MOR
1 match(es):
ID: 102 | Name: Morgan Diaz
```

## Things to try

| Input | Expected behavior |
| --- | --- |
| `abc`, `1.5`, or `9` at a menu | Error message, asks again |
| Add a record with ID `101` | Rejected as a duplicate before asking for a name |
| Name `Sam, Lee` | Rejected (no commas), asks again |
| Add a record, exit, run again | The new record is still there |
| Delete ID `999` | "Record not found" |
| Delete an existing ID, answer `n` | Delete cancelled, record kept |
| Regular user menu | No add, edit, or delete options |

## C++ careers connection

This project uses the same basics as larger C++ systems: data kept in sorted order for fast lookup, input checked before it can change stored data, and permissions that decide what each user can do. My long-term goal for this repo is a multithreaded quant backtesting engine, which is the "quantitative technology" career path from this module. Fast search over large datasets and safe handling of stored data are both core to that kind of work.
