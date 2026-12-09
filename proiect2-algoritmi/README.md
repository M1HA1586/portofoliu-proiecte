# Project 2: Algorithms and Data Structures (C)

Console program that demonstrates classic algorithms and a basic data structure.

## What it does

* **Bubble sort** – sorts numbers entered by the user
* **Quick sort** – same task, faster algorithm (divide and conquer)
* **Binary search** – sorts the array, then finds a value in O(log n)
* **Balanced brackets** – uses a stack to check `()`, `[]`, `{}` in an expression

## Concepts used

* Dynamic memory allocation (`malloc` / `free`)
* Recursion (quick sort)
* Stack implemented with a dynamic array

## How to compile and run

```bash
gcc -Wall -Wextra main.c -o main
./main
```

On Windows (MinGW / MSYS2) run `main.exe` instead of `./main`.
The compiled files (`*.exe`, `*.o`) are excluded from the repository through `.gitignore`.
