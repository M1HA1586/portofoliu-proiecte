# Project 1: Student Management System (C)

Console application for managing a list of students.

## What it does

* Add a student (ID, name, grade from 1 to 10)
* List all students
* Search a student by ID
* Delete a student
* Compute the average grade
* Save the list to a binary file (`students.bin`) and load it back

## Concepts used

* `struct` and arrays allocated dynamically (`malloc` / `realloc` / `free`)
* Binary file I/O (`fopen`, `fwrite`, `fread`)
* Input validation and a menu-driven interface

## How to compile and run

```bash
gcc -Wall -Wextra main.c -o main
./main
```

On Windows (MinGW / MSYS2) run `main.exe` instead of `./main`.
The compiled files (`*.exe`, `*.o`) are excluded from the repository through `.gitignore`.
