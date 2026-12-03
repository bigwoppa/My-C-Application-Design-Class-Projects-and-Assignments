# Assignment 8 – C++ Midway Project: Reseller Inventory Manager

A console program for tracking items bought to resell: cost, selling price, stock, and sales. Data is saved to `inventory.txt`, and a profit report can be written to `report.txt`.

**Report with explanation, concepts, and screenshots:** [output.pdf](output.pdf)

## Files

| File | Purpose |
| --- | --- |
| `main.cpp` | Menu, input validation, data-type sizes screen |
| `Item.h` / `Item.cpp` | `Item` class: one product (cost, price, quantity, units sold), file-line parsing |
| `Inventory.h` / `Inventory.cpp` | `Inventory` class: dynamic array sorted by ID, binary search, file I/O, profit report |
| `inventory.txt` | Sample data file (5 items) |
| `output.pdf` | Project report with screenshots |

## Required concepts

| Concept | Where |
| --- | --- |
| Data types & sizes | `showDataTypes()` in `main.cpp` (menu option 9) |
| File types (.txt) | `inventory.txt`, `report.txt` |
| Pointers | `Inventory::findById()` returns `Item*`; pointer loop in `findByName()`; pointer subtraction in `removeItem()` |
| Dynamic memory | `new[]` / `delete[]` and `grow()` in `Inventory` |
| Arrays | `Item` array, `CATEGORIES[]`, per-category totals, `fields[7]` in `Item::fromLine()` |
| Binary search | `Inventory::findById()` |
| Strings | names, categories, name search, line parsing |
| File I/O | `loadFromFile()`, `saveToFile()`, `writeReport()` |
| Two+ classes | `Item`, `Inventory` |

## How to run

This project has several `.cpp` files, so build them together (the VS Code "build active file" button only compiles one file):

```sh
g++ -std=c++17 -Wall main.cpp Item.cpp Inventory.cpp -o inventory
```

Windows: `./inventory.exe` · macOS/Linux: `./inventory`

Run it from this folder so it finds `inventory.txt`.
