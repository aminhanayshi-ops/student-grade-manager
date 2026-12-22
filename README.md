# Student Grade Manager (C)

A menu-driven console program for managing student grades.

## Features
- Add, list, search and delete students
- Weighted average (30% midterm, 50% final, 20% homework)
- Letter grades (AA … FF, Turkish university scale)
- Sort by average using `qsort`
- Class statistics: average, highest, lowest, pass rate
- Saves to and loads from `students.txt` automatically
- Input validation (scores must be 0–100, IDs must be unique)

## What I practised
Structs, arrays, functions, pointers, file I/O (`fopen`, `fprintf`, `fscanf`), sorting with function pointers, and safe input handling.

## Build and run
```bash
gcc -Wall -Wextra -o grades grades.c
./grades
```

## Example
```
ID       Name                       Mid   Final      HW     Avg Grade
---------------------------------------------------------------------
1001     Ali Yilmaz                80.0    90.0    70.0   83.00    BB
1002     Sara Ahmed                95.0    88.0   100.0   92.50    AA
```

## Ideas to extend
- Dynamic memory (`malloc`/`realloc`) instead of a fixed array
- Export a report to CSV
- Search by name
