# Zoo Management System

A console-based Zoo Management System written in C++ using object-oriented programming.

## Features
- Manage mammals, birds, reptiles, and sea animals.
- Add, view, search, and delete animal records.
- Store caretaker details, health records, and food schedules for animals.
- Manage staff members and visitor passes.
- Assign visitor ticket categories and display ticket prices.
- Display zoo summary counts and a text-based zoo map.
- Save animal, visitor, and staff records to text files.

## Requirements
- A C++ compiler supporting C++17 (such as g++).

## Build
```bash
g++ -std=c++17 -Wall -Wextra -pedantic ProFinalCEAZOO.cpp -o zoo_management
```

## Run
On Linux/macOS:
```bash
./zoo_management
```

On Windows, run the executable produced by your C++ compiler.

## Data files
The program uses text files for saving records, including `mammals.txt`, `birds.txt`, `reptiles.txt`, `sea_animals.txt`, `visitors.txt`, and `staff.txt`. Keep these files in the program's working directory when using saved data.

## Notes
The source compiled with C++17. The compiler reports member-initialization-order warnings in three constructors; these are warnings, not compilation errors.
