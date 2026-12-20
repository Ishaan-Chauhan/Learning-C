# 📘 Learning C

My public learning log for C: **140+ programs** written over two months, from first loops to menu-driven apps that save data to files, plus linked lists, queues, pointers and recursion.

I'm a first-year B.Tech CSE student building a strong foundation for software engineering. I started on **Turbo C++** and moved to **VS Code + gcc**, so newer programs use standard C while older ones keep their Turbo C style.

![C](https://img.shields.io/badge/C-A8B9CC?logo=c&logoColor=black)
![gcc](https://img.shields.io/badge/gcc-compiler-blue)
![VS Code](https://img.shields.io/badge/VS%20Code-editor-007ACC?logo=visualstudiocode&logoColor=white)
![Status](https://img.shields.io/badge/status-actively%20learning-brightgreen)

---

## ⭐ Featured projects

| Project | What it does | Concepts |
|---|---|---|
| [Student record system](08%20-%20Projects/student_db.c) | Add, display, search and delete student records. Data persists between runs. | `struct`, array of structs, deleting by shifting records, binary file I/O |
| [Bank account simulator](08%20-%20Projects/Bank_Simulator.C) | Create accounts, deposit, withdraw and view balances. Saved to a file. | `struct`, arrays of structs, `fwrite` / `fread`, menu-driven design |
| [Tic-Tac-Toe](08%20-%20Projects/TICTACTOE.C) | Two-player terminal game with input validation and win detection. | 2D arrays, functions, input validation, ANSI escape codes |
| [Inventory manager](08%20-%20Projects/INVENTORY.C) | Add and display stock items. Saved to a file. | `struct`, file I/O, menu-driven design |
| [Library manager](08%20-%20Projects/LIBRARY.C) | Add and display books in a small library system. | `struct`, arrays, strings |
| [Laser simulation](08%20-%20Projects/laser_simulation.c) | Visual simulation of atoms and photons (about 500 lines). | Turbo C graphics, animation, functions |
| [Linked list](07%20-%20Data%20Structures/LINKEDLIST.C) | Insert and display nodes using dynamic memory. | `malloc`, pointers, `struct Node` |
| [Queue](07%20-%20Data%20Structures/QUEUE.C) | Enqueue and dequeue operations from a menu. | arrays, data structures |

<!-- TODO: add a screenshot or sample output under each project -->

---

## 🗂️ What's inside

| Folder | Topics |
|---|---|
| [`01 - Basics`](01%20-%20Basics) | variables, data types, input/output |
| [`02 - Conditionals`](02%20-%20Conditionals) | `if` / `else`, nested conditions, menus |
| [`03 - Loops`](03%20-%20Loops) | `for`, `while`, `do-while`, loop exit, patterns |
| [`04 - Arrays`](04%20-%20Arrays) | searching, sorting, 2D arrays, character arrays |
| [`05 - Strings`](05%20-%20Strings) | string handling and `string.h` functions |
| [`06 - Functions`](06%20-%20Functions) | functions, early recursion, structs with functions |
| [`07 - Data Structures`](07%20-%20Data%20Structures) | structures, linked list, queue |
| [`08 - Projects`](08%20-%20Projects) | the larger programs listed above |
| [`09 - Practice`](09%20-%20Practice) | practice problems: primes, patterns, binary, arrays |
| [`10 - Built in Functions`](10%20-%20Built%20in%20Functions) | standard library functions |
| [`11 - User Built Functions`](11%20-%20User%20Built%20Functions) | writing my own functions |
| [`12 - Pointers`](12%20-%20Pointers) | pointers, double pointers, pointers with arrays and structs |
| [`13 - Recursion`](13%20-%20Recursion) | recursion problems and revision |

---

## ▶️ Running a program

You need a C compiler such as [gcc](https://gcc.gnu.org/).

```bash
gcc -Wall -Wextra -o tictactoe "08 - Projects/TICTACTOE.C"
./tictactoe
```

On Windows (PowerShell), run `.\tictactoe.exe` instead.

> **Note:** Programs from my Turbo C++ days use `conio.h`, `graphics.h` or `dos.h`. These won't compile with gcc as they are. Run them in Turbo C++ or DOSBox. Newer programs use standard C and compile with gcc.

---

## 🎯 Currently learning

- Structures with pointers
- Recursion
- Dynamic memory (`malloc` / `free`)

## 🛣️ Roadmap

- [ ] Port the older Turbo C programs to standard C so every program compiles with gcc
- [ ] Add input validation (negative amounts, duplicate IDs, bad input) to the record and bank programs
- [ ] Replace fixed-size arrays with dynamic memory so there is no record limit
- [ ] Rebuild the student record system with a linked list
- [ ] Move on to stacks, queues and algorithms

---

## 💡 Why this repo exists

To practice consistently, track my progress, and build a foundation for larger projects in software engineering.
