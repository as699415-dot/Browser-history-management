# Browser History Management System

## 1. Project Overview

The **Browser History Management System** is a console-based application developed using the C programming language. It simulates how a web browser manages visited websites using Stack and Doubly Linked List data structures.

The project demonstrates the practical implementation of Data Structures and Algorithms (DSA).

## 2. Features

The project provides the following six features:

1. **Visit New Website** – Enter and visit a new website.
2. **View Current Website** – Display the currently open website.
3. **Go Back** – Navigate to the previously visited website.
4. **Go Forward** – Return to the website visited before pressing Back.
5. **View Complete History** – Display all visited websites.
6. **Clear Browsing History** – Delete all stored browsing history.

## 3. Data Structures Used

### Stack

Two stacks are used:

- **Back Stack:** Stores previously visited websites.
- **Forward Stack:** Stores websites that can be revisited using the Forward operation.

Both stacks follow the LIFO (Last In, First Out) principle.

### Doubly Linked List

A Doubly Linked List stores the complete browsing history.

Each node contains:
- Website URL
- Pointer to the previous node
- Pointer to the next node

### Current Website

A character array stores the currently open website.

## 4. Technologies Used

- C Programming Language
- Stack
- Doubly Linked List
- Arrays
- Pointers
- Dynamic Memory Allocation (`malloc()` and `free()`)

## 5. Project Structure

```text
Browser-History-Management/
│
├── main.c
└── README.md
```

## 6. How to Compile and Run

**Requirements:** GCC compiler and VS Code (or any C compiler).

Open the project folder in VS Code and open the terminal.

Compile the program:

```bash
gcc main.c -o browser_history.exe
```

Run the program on Windows:

```powershell
.\browser_history.exe
```

## 7. Working of the Project

- When a new website is visited, it is added to the Doubly Linked List.
- The previous current website is pushed into the Back Stack.
- The Back operation moves the current website into the Forward Stack.
- The Forward operation moves the current website into the Back Stack.
- Visiting a new website after going Back clears the Forward Stack.
- Complete browsing history is maintained separately using the Doubly Linked List.
- The Clear History option removes all stored websites and resets the navigation stacks.

## 8. Limitations

- The project is a console-based simulation.
- It does not open actual websites or connect to the internet.
- Browsing history is not permanently saved after the program closes.
- Each stack has a maximum capacity of 100 websites.

## 9. Conclusion

This project demonstrates how Stack and Doubly Linked List data structures can be used together to simulate browser navigation and manage browsing history.

It provides practical understanding of stack operations, pointers, structures, and dynamic memory allocation in C.

---

**Programming Language:** C  
**Project Type:** Data Structures and Algorithms (DSA)  
**Author:** 
